// MIT License
//
// Copyright (c) 2024 Miguel Ángel González Santamarta
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#include <exception>
#include <memory>
#include <vector>

#include "audio_common_dsp/audio_converter.hpp"
#include "whisper.h"
#include "whisper_ros/whisper_server_node.hpp"

using namespace whisper_ros;
using std::placeholders::_1;
using std::placeholders::_2;

WhisperServerNode::WhisperServerNode() : WhisperBaseNode() {
  RCLCPP_INFO(this->get_logger(), "WhisperServer node started");
}

void WhisperServerNode::activate_ros_interfaces() {
  this->enable_silero_client_ =
      this->create_client<std_srvs::srv::SetBool>("enable_vad");

  this->subscription_ =
      this->create_subscription<audio_common_msgs::msg::AudioStamped>(
          "vad", 10, std::bind(&WhisperServerNode::vad_callback, this, _1));

  this->goal_handle_ = nullptr;
  this->action_server_ = rclcpp_action::create_server<STT>(
      this, "listen", std::bind(&WhisperServerNode::handle_goal, this, _1, _2),
      std::bind(&WhisperServerNode::handle_cancel, this, _1),
      std::bind(&WhisperServerNode::handle_accepted, this, _1));
}

void WhisperServerNode::deactivate_ros_interfaces() {

  this->enable_silero_client_.reset();
  this->enable_silero_client_ = nullptr;

  this->subscription_.reset();
  this->subscription_ = nullptr;

  this->action_server_.reset();
  this->action_server_ = nullptr;
}

void WhisperServerNode::enable_silero(bool enable) {

  auto req = std::make_shared<std_srvs::srv::SetBool::Request>();
  req->data = enable;

  this->enable_silero_client_->wait_for_service();
  this->enable_silero_client_->async_send_request(req);
}

void WhisperServerNode::vad_callback(
    const audio_common_msgs::msg::AudioStamped::SharedPtr msg) {

  this->enable_silero(false);

  std::vector<float> audio;
  try {
    audio = audio_common_dsp::AudioConverter::to_mono_float(
        msg->audio.audio_data, msg->audio.info.format,
        msg->audio.info.channels);
  } catch (const std::exception &e) {
    RCLCPP_ERROR(this->get_logger(), "Error while converting VAD audio: %s",
                 e.what());
    return;
  }

  auto transcription = this->transcribe(audio);

  {
    std::lock_guard<std::mutex> lock(this->transcription_mutex);
    this->transcription_msg = transcription;
  }

  this->transcription_cond.notify_all();
}

rclcpp_action::GoalResponse
WhisperServerNode::handle_goal(const rclcpp_action::GoalUUID &uuid,
                               std::shared_ptr<const STT::Goal> goal) {
  (void)uuid;
  (void)goal;

  if (this->goal_handle_ != nullptr && this->goal_handle_->is_active()) {
    return rclcpp_action::GoalResponse::REJECT;
  }

  return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
}

rclcpp_action::CancelResponse WhisperServerNode::handle_cancel(
    const std::shared_ptr<GoalHandleSTT> goal_handle) {
  (void)goal_handle;

  RCLCPP_INFO(this->get_logger(), "Received request to cancel Whisper node");
  this->enable_silero(false);
  this->transcription_cond.notify_all();

  return rclcpp_action::CancelResponse::ACCEPT;
}

void WhisperServerNode::handle_accepted(
    const std::shared_ptr<GoalHandleSTT> goal_handle) {
  this->goal_handle_ = goal_handle;
  std::thread{std::bind(&WhisperServerNode::execute, this, _1), goal_handle}
      .detach();
}

void WhisperServerNode::execute(
    const std::shared_ptr<GoalHandleSTT> goal_handle) {

  // get goal data
  this->goal_handle_ = goal_handle;
  auto goal = goal_handle->get_goal();
  auto result = std::make_shared<STT::Result>();

  if (!this->whisper) {
    RCLCPP_ERROR(this->get_logger(),
                 "Cannot execute STT goal: Whisper is not initialized");
    if (goal_handle->is_active()) {
      goal_handle->abort(result);
    }
    return;
  }

  bool prompt_changed = false;
  bool grammar_changed = false;
  bool language_changed = false;

  auto restore_state = [&]() {
    if (prompt_changed) {
      if (this->initial_prompt.empty()) {
        this->whisper->reset_init_prompt();
      } else {
        this->whisper->set_init_prompt(this->initial_prompt);
      }
      prompt_changed = false;
    }
    if (grammar_changed) {
      this->whisper->reset_grammar();
      grammar_changed = false;
    }
    if (language_changed) {
      this->set_whisper_language("");
      language_changed = false;
    }
  };

  if (!goal->grammar_config.grammar.empty()) {
    try {
      if (!this->whisper->set_grammar(
              goal->grammar_config.grammar, goal->grammar_config.start_rule,
              static_cast<float>(goal->grammar_config.grammar_penalty))) {
        RCLCPP_ERROR(this->get_logger(), "Failed to set grammar");
        restore_state();
        if (goal_handle->is_active()) {
          goal_handle->abort(result);
        }
        return;
      }

    } catch (const std::exception &e) {
      RCLCPP_ERROR(this->get_logger(), "Failed to set grammar: %s", e.what());
      restore_state();
      if (goal_handle->is_active()) {
        goal_handle->abort(result);
      }
      return;
    }

    grammar_changed = true;
  }

  if (!goal->prompt.empty()) {
    this->whisper->set_init_prompt(goal->prompt);
    prompt_changed = true;
  }

  if (!goal->language.empty()) {
    if (!this->set_whisper_language(goal->language)) {
      RCLCPP_ERROR(this->get_logger(), "Failed to set language '%s'",
                   goal->language.c_str());
      restore_state();
      if (goal_handle->is_active()) {
        goal_handle->abort(result);
      }
      return;
    }
    language_changed = true;
  }

  {
    std::lock_guard<std::mutex> lock(this->transcription_mutex);
    this->transcription_msg = audio_common_msgs::msg::Transcription();
  }

  this->enable_silero(true);

  // wait for text
  {
    std::unique_lock<std::mutex> lock(this->transcription_mutex);
    while (this->transcription_msg.text.empty() &&
           !goal_handle->is_canceling()) {
      this->transcription_cond.wait(lock);
    }
  }

  audio_common_msgs::msg::Transcription transcription;
  {
    std::lock_guard<std::mutex> lock(this->transcription_mutex);
    transcription = this->transcription_msg;
  }

  restore_state();
  this->enable_silero(false);

  if (goal_handle->is_canceling()) {
    goal_handle->canceled(result);

  } else {
    result->transcription = transcription;
    goal_handle->succeed(result);
  }
}
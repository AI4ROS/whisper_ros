cmake_minimum_required(VERSION 3.10)
project(whisper_ros)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(rclcpp_lifecycle REQUIRED)
find_package(std_msgs REQUIRED)
find_package(std_srvs REQUIRED)
find_package(audio_common_msgs REQUIRED)
find_package(audio_common_dsp REQUIRED)
find_package(whisper_cpp_vendor REQUIRED)
find_package(huggingface_hub_cpp REQUIRED)
find_package(Threads REQUIRED)

include_directories(
  include
)

# whisper_node
add_executable(whisper_node
  src/whisper_main.cpp
  src/whisper_ros/whisper_node.cpp
  src/whisper_ros/whisper_base_node.cpp
  src/whisper_ros/whisper.cpp
  src/whisper_utils/logs.cpp
  src/whisper_utils/download_model.cpp
)
target_link_libraries(whisper_node
  rclcpp::rclcpp
  rclcpp_lifecycle::rclcpp_lifecycle
  whisper_cpp_vendor::grammar
  whisper_cpp_vendor::whisper
  huggingface_hub_cpp::huggingface_hub_cpp
  ${std_msgs_TARGETS}
  ${std_srvs_TARGETS}
  ${audio_common_msgs_TARGETS}
  audio_common_dsp::audio_common_dsp
)

# whisper_server_node
add_executable(whisper_server_node
  src/whisper_server_main.cpp
  src/whisper_ros/whisper_server_node.cpp
  src/whisper_ros/whisper_base_node.cpp
  src/whisper_ros/whisper.cpp
  src/whisper_utils/logs.cpp
  src/whisper_utils/download_model.cpp
)
target_link_libraries(whisper_server_node
  rclcpp::rclcpp
  rclcpp_action::rclcpp_action
  rclcpp_lifecycle::rclcpp_lifecycle
  whisper_cpp_vendor::grammar
  whisper_cpp_vendor::whisper
  huggingface_hub_cpp::huggingface_hub_cpp
  ${std_msgs_TARGETS}
  ${std_srvs_TARGETS}
  ${audio_common_msgs_TARGETS}
  audio_common_dsp::audio_common_dsp
)

# Export dependencies
ament_export_dependencies(whisper_cpp_vendor)

# Install
install(TARGETS
  whisper_node
  DESTINATION lib/${PROJECT_NAME}
)

install(TARGETS
  whisper_server_node
  DESTINATION lib/${PROJECT_NAME}
)

# TEST
if(BUILD_TESTING)
  find_package(ament_cmake_clang_format REQUIRED)
  ament_clang_format(CONFIG_FILE .clang-format)
endif()

ament_package()
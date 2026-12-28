// MIT License
//
// Copyright (C) 2025 Miguel Ángel González Santamarta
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

#ifndef WHISPER_UTILS__MODEL_DOWNLOAD_HPP
#define WHISPER_UTILS__MODEL_DOWNLOAD_HPP

#include "huggingface_hub.h"
#include "whisper_utils/logs.hpp"

namespace whisper_utils {

/**
 * @brief Download a model and its shards from HF Hub.
 *
 * This function takes a repo and a file to download and return the path of the
 * downloaded file.
 *
 * @param repo_id The repo name from HF.
 * @param filename The filename from the repo.
 * @return The path of the downloaded file.
 */
std::string download_model(const std::string &repo_id,
                           const std::string &filename);

} // namespace whisper_utils

#endif // WHISPER_UTILS__MODEL_DOWNLOAD_HPP
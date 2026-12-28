// MIT License
//
// Copyright (C) 2024 Miguel Ángel González Santamarta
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

#include "whisper_utils/logs.hpp"

namespace whisper_utils {

/**
 * @brief Default error logging function.
 *
 * This function logs an error message to stderr with the format:
 * [ERROR] [file:function:line] message.
 *
 * @param file The name of the source file where the log function is called.
 * @param function The name of the function where the log function is called.
 * @param line The line number in the source file where the log function is
 * called.
 * @param text The format string for the log message.
 * @param ... Additional arguments for the format string.
 */
void default_log_error(const char *file, const char *function, int line,
                       const char *text, ...) {
  va_list args;
  va_start(args, text);
  fprintf(stderr, "[ERROR] [%s:%s:%d] ", file, function, line);
  vfprintf(stderr, text, args);
  fprintf(stderr, "\n");
  va_end(args);
}

/**
 * @brief Default warning logging function.
 *
 * This function logs a warning message to stderr with the format:
 * [WARN] [file:function:line] message.
 *
 * @param file The name of the source file where the log function is called.
 * @param function The name of the function where the log function is called.
 * @param line The line number in the source file where the log function is
 * called.
 * @param text The format string for the log message.
 * @param ... Additional arguments for the format string.
 */
void default_log_warn(const char *file, const char *function, int line,
                      const char *text, ...) {
  va_list args;
  va_start(args, text);
  fprintf(stderr, "[WARN] [%s:%s:%d] ", file, function, line);
  vfprintf(stderr, text, args);
  fprintf(stderr, "\n");
  va_end(args);
}

/**
 * @brief Default info logging function.
 *
 * This function logs an informational message to stderr with the format:
 * [INFO] [file:function:line] message.
 *
 * @param file The name of the source file where the log function is called.
 * @param function The name of the function where the log function is called.
 * @param line The line number in the source file where the log function is
 * called.
 * @param text The format string for the log message.
 * @param ... Additional arguments for the format string.
 */
void default_log_info(const char *file, const char *function, int line,
                      const char *text, ...) {
  va_list args;
  va_start(args, text);
  fprintf(stderr, "[INFO] [%s:%s:%d] ", file, function, line);
  vfprintf(stderr, text, args);
  fprintf(stderr, "\n");
  va_end(args);
}

/**
 * @brief Default debug logging function.
 *
 * This function logs a debug message to stderr with the format:
 * [DEBUG] [file:function:line] message.
 *
 * @param file The name of the source file where the log function is called.
 * @param function The name of the function where the log function is called.
 * @param line The line number in the source file where the log function is
 * called.
 * @param text The format string for the log message.
 * @param ... Additional arguments for the format string.
 */
void default_log_debug(const char *file, const char *function, int line,
                       const char *text, ...) {
  va_list args;
  va_start(args, text);
  fprintf(stderr, "[DEBUG] [%s:%s:%d] ", file, function, line);
  vfprintf(stderr, text, args);
  fprintf(stderr, "\n");
  va_end(args);
}

// Initialize the function pointers with default log functions
LogFunction log_error = default_log_error;
LogFunction log_warn = default_log_warn;
LogFunction log_info = default_log_info;
LogFunction log_debug = default_log_debug;

// Initialize the log level to INFO
LogLevel log_level = INFO;

void set_log_level(LogLevel level) { whisper_utils::log_level = level; }

} // namespace whisper_utils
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

#ifndef WHISPER_UTILS__LOGS_HPP
#define WHISPER_UTILS__LOGS_HPP

#include <cstdarg>
#include <cstdio>
#include <cstring>

namespace whisper_utils {

/**
 * @brief Type definition for a logging function.
 *
 * This type represents a function pointer that takes a file name,
 * function name, line number, log message, and a variable number of
 * additional arguments for formatting the log message.
 *
 * @param file The name of the source file where the log function is called.
 * @param function The name of the function where the log function is called.
 * @param line The line number in the source file where the log function is
 * called.
 * @param text The format string for the log message, similar to printf.
 * @param ... Additional arguments for the format string.
 */
typedef void (*LogFunction)(const char *file, const char *function, int line,
                            const char *text, ...);

// Declare function pointers for logging at different severity levels
extern LogFunction log_error; ///< Pointer to the error logging function
extern LogFunction log_warn;  ///< Pointer to the warning logging function
extern LogFunction log_info;  ///< Pointer to the info logging function
extern LogFunction log_debug; ///< Pointer to the debug logging function

/**
 * @brief Enum representing different log levels for controlling log verbosity.
 *
 * This enum defines the severity levels of logs that can be used to control
 * which log messages should be displayed. The levels are ordered from most
 * severe to least severe. Only logs at or above the current log level will be
 * shown.
 */
enum LogLevel {
  /// Log level for error messages. Only critical errors should be logged.
  ERROR = 0,
  /// Log level for warning messages. Indicate potential issues that are not
  /// critical.
  WARN,
  /// Log level for informational messages. General runtime information about
  /// the system's state.
  INFO,
  /// Log level for debug messages. Used for detailed information, mainly for
  /// developers.
  DEBUG
};

/**
 * @brief The current log level for the application.
 *
 * This global variable holds the current log level, which determines the
 * verbosity of the logs. Logs at or above this level will be displayed. The
 * default level is set to INFO.
 */
extern LogLevel log_level;

/**
 * @brief Extracts the filename from a given file path.
 *
 * This function takes a full path to a file and returns just the file name.
 *
 * @param path The full path to the file.
 * @return A pointer to the extracted filename.
 */
inline const char *extract_filename(const char *path) {
  const char *filename = std::strrchr(path, '/');
  if (!filename) {
    filename = std::strrchr(path, '\\'); // handle Windows-style paths
  }
  return filename ? filename + 1 : path;
}

/**
 * @brief Logs an error message.
 *
 * This function logs an error message with the specified file, function,
 * line number, and format string.
 *
 * @param file The name of the source file where the log function is called.
 * @param function The name of the function where the log function is called.
 * @param line The line number in the source file where the log function is
 * called.
 * @param text The format string for the log message, similar to printf.
 * @param ... Additional arguments for the format string.
 */
#define WHISPER_LOG_ERROR(text, ...)                                           \
  if (whisper_utils::log_level >= whisper_utils::ERROR)                        \
  whisper_utils::log_error(whisper_utils::extract_filename(__FILE__),          \
                           __FUNCTION__, __LINE__, text, ##__VA_ARGS__)

/**
 * @brief Logs a warning message.
 *
 * This function logs a warning message with the specified file, function,
 * line number, and format string.
 *
 * @param file The name of the source file where the log function is called.
 * @param function The name of the function where the log function is called.
 * @param line The line number in the source file where the log function is
 * called.
 * @param text The format string for the log message, similar to printf.
 * @param ... Additional arguments for the format string.
 */
#define WHISPER_LOG_WARN(text, ...)                                            \
  if (whisper_utils::log_level >= whisper_utils::WARN)                         \
  whisper_utils::log_warn(whisper_utils::extract_filename(__FILE__),           \
                          __FUNCTION__, __LINE__, text, ##__VA_ARGS__)

/**
 * @brief Logs an info message.
 *
 * This function logs an info message with the specified file, function,
 * line number, and format string.
 *
 * @param file The name of the source file where the log function is called.
 * @param function The name of the function where the log function is called.
 * @param line The line number in the source file where the log function is
 * called.
 * @param text The format string for the log message, similar to printf.
 * @param ... Additional arguments for the format string.
 */
#define WHISPER_LOG_INFO(text, ...)                                            \
  if (whisper_utils::log_level >= whisper_utils::INFO)                         \
  whisper_utils::log_info(whisper_utils::extract_filename(__FILE__),           \
                          __FUNCTION__, __LINE__, text, ##__VA_ARGS__)

/**
 * @brief Logs a debug message.
 *
 * This function logs a debug message with the specified file, function,
 * line number, and format string.
 *
 * @param file The name of the source file where the log function is called.
 * @param function The name of the function where the log function is called.
 * @param line The line number in the source file where the log function is
 * called.
 * @param text The format string for the log message, similar to printf.
 * @param ... Additional arguments for the format string.
 */
#define WHISPER_LOG_DEBUG(text, ...)                                           \
  if (whisper_utils::log_level >= whisper_utils::DEBUG)                        \
  whisper_utils::log_debug(whisper_utils::extract_filename(__FILE__),          \
                           __FUNCTION__, __LINE__, text, ##__VA_ARGS__)

/**
 * @brief Sets the log level for the logs.
 *
 * This function allows the user to specify the log level error, warning, info,
 * or debug.
 *
 * @param log_level Log level.
 */
void set_log_level(LogLevel level);

} // namespace whisper_utils

#endif // WHISPER_UTILS__LOGS_HPP
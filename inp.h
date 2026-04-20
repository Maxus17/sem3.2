#ifndef INP_H
#define INP_H

#include <iostream>

/**
 * @brief Processes stream errors and handles different error states
 *
 * This function checks the stream state and handles different error conditions:
 * - If the stream is bad(), throws runtime_error with "CRITICAL_ERROR"
 * - If EOF is reached, throws runtime_error with "EOF"
 * - If fail() is set, clears the fail state and ignores remaining input until newline
 *
 * @param in Reference to the input stream to process
 * @throws std::runtime_error for critical errors or EOF conditions
 */
void process_error(std::istream& in);

/**
 * @brief Reads and validates long long input from standard input
 *
 * Reads an long long value from std::cin with robust error handling.
 * Continuously prompts for input until valid positive long long is provided.
 * Uses process_error() to handle stream errors and automatically recovers from invalid input.
 * Ensures the returned value is non-negative (>= 0).
 *
 * @return int Validated non-negative long long value
 * @throws std::runtime_error Propagates exceptions from process_error()
 */
long long input();

/**
 * @brief Reads a line of text from input stream with optional buffer clearing
 *
 * Reads a complete line of text from the specified input stream.
 * Optionally clears the input buffer before reading to remove any pending input.
 * Displays a prompt message and ensures the stream is in good state after reading.
 * Automatically handles stream errors and retries until successful.
 *
 * @param in Reference to the input stream to read from
 * @param message Prompt message to display before reading input
 * @param flag_clear If true, clears input buffer before reading
 * @return std::string The line of text read from input
 * @throws std::runtime_error Propagates exceptions from process_error()
 */
std::string readline(std::istream& in, const std::string& message, bool flag_clear);

#endif
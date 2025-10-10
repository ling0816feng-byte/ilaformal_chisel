/***************************************************************************************
* IBuffer Utility Functions Header
* 
* This file declares utility functions for the IBuffer ILA verification framework.
***************************************************************************************/

#ifndef IBUFFER_UTILS_H
#define IBUFFER_UTILS_H

#include "xiangshan_common.h"
#include <chrono>
#include <fstream>
#include <random>
#include <vector>

namespace xiangshan_ila {

// =============================================================================
// Verification Helper Functions
// =============================================================================

/**
 * @brief Convert verification result to string
 * @param result Verification result enum
 * @return String representation
 */
std::string verification_result_to_string(VerificationResult result);

/**
 * @brief Print comprehensive verification summary
 * @param summary Verification summary structure
 */
void print_verification_summary(const VerificationSummary& summary);

/**
 * @brief Save verification report to file
 * @param summary Verification summary
 * @param filename Output filename
 */
void save_verification_report(const VerificationSummary& summary, const std::string& filename);

// =============================================================================
// Random Test Generation
// =============================================================================

/**
 * @brief Generate random instruction sequence
 * @param count Number of instructions
 * @param seed Random seed
 * @return Vector of random instructions
 */
std::vector<uint32_t> generate_random_instructions(int count, uint32_t seed = 0);

/**
 * @brief Generate random PC sequence
 * @param count Number of PCs
 * @param base_pc Base PC address
 * @param seed Random seed
 * @return Vector of random PCs
 */
std::vector<uint64_t> generate_random_pcs(int count, uint64_t base_pc = 0x80000000, uint32_t seed = 0);

/**
 * @brief Generate random valid/enable mask
 * @param width Mask width
 * @param density Probability of bit being set (0.0 to 1.0)
 * @param seed Random seed
 * @return Random mask
 */
uint32_t generate_random_mask(int width, double density = 0.5, uint32_t seed = 0);

// =============================================================================
// File I/O Utilities
// =============================================================================

/**
 * @brief Create directory if it doesn't exist
 * @param path Directory path
 * @return true if successful
 */
bool create_directory(const std::string& path);

/**
 * @brief Check if file exists
 * @param filename File path
 * @return true if file exists
 */
bool file_exists(const std::string& filename);

/**
 * @brief Write string to file
 * @param filename Output file path
 * @param content Content to write
 * @return true if successful
 */
bool write_file(const std::string& filename, const std::string& content);

/**
 * @brief Read entire file to string
 * @param filename Input file path
 * @return File content or empty string if failed
 */
std::string read_file(const std::string& filename);

// =============================================================================
// String Utilities
// =============================================================================

/**
 * @brief Split string by delimiter
 * @param str Input string
 * @param delimiter Delimiter character
 * @return Vector of split strings
 */
std::vector<std::string> split_string(const std::string& str, char delimiter);

/**
 * @brief Join strings with separator
 * @param strings Vector of strings to join
 * @param separator Separator string
 * @return Joined string
 */
std::string join_strings(const std::vector<std::string>& strings, const std::string& separator);

/**
 * @brief Format size in bytes to human readable format
 * @param bytes Size in bytes
 * @return Formatted string (e.g., "1.5 MB")
 */
std::string format_bytes(uint64_t bytes);

} // namespace xiangshan_ila

#endif // IBUFFER_UTILS_H
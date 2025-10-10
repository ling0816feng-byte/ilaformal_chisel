/***************************************************************************************
* XiangShan Common Definitions
* 
* This file contains common definitions, constants, and utilities used across
* the XiangShan IBuffer ILA verification framework.
***************************************************************************************/

#ifndef XIANGSHAN_COMMON_H
#define XIANGSHAN_COMMON_H

#include <cstdint>
#include <string>
#include <vector>
#include <memory>
#include <chrono>

namespace xiangshan_ila {

// =============================================================================
// XiangShan Configuration Constants
// =============================================================================

// IBuffer Configuration
constexpr int IBUF_SIZE = 64;              // Total buffer size
constexpr int IBUF_NBANK = 8;              // Number of banks
constexpr int DECODE_WIDTH = 6;             // Number of decode ports
constexpr int PREDICT_WIDTH = 8;            // Number of prediction ports

// Architecture Constants
constexpr int VADDR_BITS = 39;              // Virtual address width
constexpr int PADDR_BITS = 36;              // Physical address width
constexpr int INST_WIDTH = 32;              // Instruction width
constexpr int PC_WIDTH = 39;                // PC width
constexpr int EXCEPTION_WIDTH = 16;          // Exception vector width
constexpr int FTQ_SIZE = 64;                // FTQ size

// Memory and Cache
constexpr int L1_CACHE_WAYS = 8;            // L1 cache associativity
constexpr int L1_CACHE_SETS = 64;           // L1 cache sets
constexpr int CACHE_LINE_SIZE = 64;         // Cache line size in bytes

// Pipeline Configuration  
constexpr int RENAME_WIDTH = 6;             // Rename width
constexpr int COMMIT_WIDTH = 6;             // Commit width
constexpr int ISSUE_WIDTH = 6;              // Issue width

// =============================================================================
// IBuffer Entry Structure  
// =============================================================================

struct IBufEntry {
    uint32_t inst;                          // 32-bit instruction
    uint64_t pc;                            // Program counter
    uint32_t foldpc;                        // Folded PC for prediction
    bool pred_taken;                        // Branch prediction taken
    uint32_t ftq_ptr;                       // FTQ pointer
    uint32_t ftq_offset;                    // FTQ offset within entry
    uint32_t exception_type;                // Exception type encoding
    bool backend_exception;                 // Backend exception flag
    bool triggered;                         // Debug trigger activated
    bool is_last_in_ftq;                   // Last instruction in FTQ entry
    
    // Default constructor
    IBufEntry() : inst(0), pc(0), foldpc(0), pred_taken(false), 
                  ftq_ptr(0), ftq_offset(0), exception_type(0), 
                  backend_exception(false), triggered(false), 
                  is_last_in_ftq(false) {}
    
    // Equality operator for testing
    bool operator==(const IBufEntry& other) const {
        return inst == other.inst && pc == other.pc && 
               foldpc == other.foldpc && pred_taken == other.pred_taken &&
               ftq_ptr == other.ftq_ptr && ftq_offset == other.ftq_offset &&
               exception_type == other.exception_type && 
               backend_exception == other.backend_exception &&
               triggered == other.triggered && 
               is_last_in_ftq == other.is_last_in_ftq;
    }
};

// =============================================================================
// Exception Types (from XiangShan)
// =============================================================================

enum class ExceptionType : uint32_t {
    NONE = 0,
    INSTRUCTION_PAGE_FAULT = 1,
    INSTRUCTION_GUEST_PAGE_FAULT = 2, 
    INSTRUCTION_ACCESS_FAULT = 3,
    ILLEGAL_INSTRUCTION = 4,
    CROSS_PAGE_FAULT = 5,
    // Add more as needed
};

// =============================================================================
// Verification Configuration
// =============================================================================

struct VerificationConfig {
    int bmc_bound;                          // BMC bound (number of steps)
    bool verbose;                           // Verbose output
    bool save_traces;                       // Save counterexample traces
    bool parallel_verification;             // Enable parallel verification
    int timeout_seconds;                    // Timeout for each property
    std::string output_dir;                 // Output directory for results
    
    // Default constructor
    VerificationConfig() 
        : bmc_bound(20), verbose(true), save_traces(true), 
          parallel_verification(false), timeout_seconds(300),
          output_dir("verification_results") {}
};

// =============================================================================
// Utility Functions
// =============================================================================

/**
 * @brief Calculate log base 2 ceiling
 * @param n Input number
 * @return Ceiling of log2(n)
 */
inline constexpr int log2_ceil(int n) {
    return (n <= 1) ? 0 : log2_ceil((n + 1) / 2) + 1;
}

/**
 * @brief Convert instruction to string representation
 * @param inst 32-bit instruction
 * @return String representation
 */
std::string inst_to_string(uint32_t inst);

/**
 * @brief Convert PC to string representation  
 * @param pc Program counter
 * @return String representation
 */
std::string pc_to_string(uint64_t pc);

/**
 * @brief Convert exception type to string
 * @param exception_type Exception type code
 * @return Human-readable exception name
 */
std::string exception_to_string(uint32_t exception_type);

/**
 * @brief Print IBufEntry in human-readable format
 * @param entry IBuffer entry to print
 * @return String representation of entry
 */
std::string ibuf_entry_to_string(const IBufEntry& entry);

// =============================================================================
// Debug and Logging Utilities
// =============================================================================

enum class LogLevel {
    DEBUG = 0,
    INFO = 1,
    WARNING = 2,
    ERROR = 3,
    FATAL = 4
};

/**
 * @brief Logging function with level control
 * @param level Log level
 * @param message Log message
 */
void log_message(LogLevel level, const std::string& message);

/**
 * @brief Set global log level
 * @param level Minimum log level to display
 */
void set_log_level(LogLevel level);

// Convenience macros for logging
#define LOG_DEBUG(msg) log_message(LogLevel::DEBUG, msg)
#define LOG_INFO(msg) log_message(LogLevel::INFO, msg)
#define LOG_WARNING(msg) log_message(LogLevel::WARNING, msg)
#define LOG_ERROR(msg) log_message(LogLevel::ERROR, msg)
#define LOG_FATAL(msg) log_message(LogLevel::FATAL, msg)

// =============================================================================
// Performance Measurement
// =============================================================================

/**
 * @brief Simple timer class for performance measurement
 */
class Timer {
public:
    Timer();
    void start();
    void stop();
    double elapsed_ms() const;
    double elapsed_s() const;
    
private:
    std::chrono::high_resolution_clock::time_point start_time_;
    std::chrono::high_resolution_clock::time_point end_time_;
    bool is_running_;
};

// =============================================================================
// Verification Result Types
// =============================================================================

enum class VerificationResult {
    PASS,           // Property holds
    FAIL,           // Property violated  
    UNKNOWN,        // Cannot determine (timeout/error)
    TIMEOUT,        // Verification timeout
    ERROR           // Internal error
};

struct PropertyResult {
    std::string property_name;              // 性质名称
    VerificationResult result;              // 验证结果
    double verification_time_ms;            // 验证耗时（毫秒）
    int bmc_bound_used;                     // 使用的BMC边界
    std::string counterexample_file;        // 反例文件路径
    std::string error_message;              // 错误信息
    
    PropertyResult(const std::string& name) 
        : property_name(name), result(VerificationResult::UNKNOWN),
          verification_time_ms(0.0), bmc_bound_used(0) {}
};

struct VerificationSummary {
    std::vector<PropertyResult> safety_results;        // 安全性质结果列表
    std::vector<PropertyResult> functional_results;    // 功能性质结果列表
    double total_time_ms;                              // 总验证时间
    int total_properties;                              // 总性质数量
    int passed_properties;                             // 通过的性质数量
    int failed_properties;                             // 失败的性质数量
    int error_properties;                              // 错误的性质数量
    
    VerificationSummary() 
        : total_time_ms(0.0), total_properties(0), passed_properties(0),
          failed_properties(0), error_properties(0) {}
};

} // namespace xiangshan_ila

#endif // XIANGSHAN_COMMON_H
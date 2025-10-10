/***************************************************************************************
* IBuffer Utility Functions
* 
* This file contains utility functions for the IBuffer ILA verification framework,
* including logging, timing, and helper functions.
***************************************************************************************/

#include "ibuffer_utils.h"
#include "xiangshan_common.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <chrono>
#include <ctime>

namespace xiangshan_ila {

// Global log level
static LogLevel g_log_level = LogLevel::INFO;

// =============================================================================
// Utility Function Implementations
// =============================================================================

std::string inst_to_string(uint32_t inst) {
    std::ostringstream oss;
    oss << "0x" << std::hex << std::setfill('0') << std::setw(8) << inst;
    return oss.str();
}

std::string pc_to_string(uint64_t pc) {
    std::ostringstream oss;
    oss << "0x" << std::hex << std::setfill('0') << std::setw(16) << pc;
    return oss.str();
}

std::string exception_to_string(uint32_t exception_type) {
    switch (static_cast<ExceptionType>(exception_type)) {
        case ExceptionType::NONE:
            return "None";
        case ExceptionType::INSTRUCTION_PAGE_FAULT:
            return "InstructionPageFault";
        case ExceptionType::INSTRUCTION_GUEST_PAGE_FAULT:
            return "InstructionGuestPageFault";
        case ExceptionType::INSTRUCTION_ACCESS_FAULT:
            return "InstructionAccessFault";
        case ExceptionType::ILLEGAL_INSTRUCTION:
            return "IllegalInstruction";
        case ExceptionType::CROSS_PAGE_FAULT:
            return "CrossPageFault";
        default:
            return "Unknown(" + std::to_string(exception_type) + ")";
    }
}

std::string ibuf_entry_to_string(const IBufEntry& entry) {
    std::ostringstream oss;
    oss << "IBufEntry{"
        << "inst=" << inst_to_string(entry.inst)
        << ", pc=" << pc_to_string(entry.pc)
        << ", foldpc=0x" << std::hex << entry.foldpc
        << ", pred_taken=" << (entry.pred_taken ? "true" : "false")
        << ", ftq_ptr=" << std::dec << entry.ftq_ptr
        << ", ftq_offset=" << entry.ftq_offset
        << ", exception=" << exception_to_string(entry.exception_type)
        << ", backend_exc=" << (entry.backend_exception ? "true" : "false")
        << ", triggered=" << (entry.triggered ? "true" : "false")
        << ", last_in_ftq=" << (entry.is_last_in_ftq ? "true" : "false")
        << "}";
    return oss.str();
}

// =============================================================================
// Logging Implementation
// =============================================================================

std::string log_level_to_string(LogLevel level) {
    switch (level) {
        case LogLevel::DEBUG:   return "DEBUG";
        case LogLevel::INFO:    return "INFO";
        case LogLevel::WARNING: return "WARN";
        case LogLevel::ERROR:   return "ERROR";
        case LogLevel::FATAL:   return "FATAL";
        default:                return "UNKNOWN";
    }
}

std::string get_timestamp() {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;
    
    std::ostringstream oss;
    oss << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S");
    oss << "." << std::setfill('0') << std::setw(3) << ms.count();
    return oss.str();
}

void log_message(LogLevel level, const std::string& message) {
    if (level < g_log_level) {
        return;
    }
    
    std::ostream& out = (level >= LogLevel::ERROR) ? std::cerr : std::cout;
    
    // Color codes for different log levels
    std::string color_code;
    std::string reset_code = "\033[0m";
    
    switch (level) {
        case LogLevel::DEBUG:   color_code = "\033[36m"; break; // Cyan
        case LogLevel::INFO:    color_code = "\033[32m"; break; // Green
        case LogLevel::WARNING: color_code = "\033[33m"; break; // Yellow
        case LogLevel::ERROR:   color_code = "\033[31m"; break; // Red
        case LogLevel::FATAL:   color_code = "\033[35m"; break; // Magenta
    }
    
    out << color_code << "[" << get_timestamp() << "] "
        << "[" << log_level_to_string(level) << "] "
        << message << reset_code << std::endl;
        
    if (level == LogLevel::FATAL) {
        std::exit(1);
    }
}

void set_log_level(LogLevel level) {
    g_log_level = level;
}

// =============================================================================
// Timer Implementation
// =============================================================================

Timer::Timer() : is_running_(false) {}

void Timer::start() {
    start_time_ = std::chrono::high_resolution_clock::now();
    is_running_ = true;
}

void Timer::stop() {
    if (is_running_) {
        end_time_ = std::chrono::high_resolution_clock::now();
        is_running_ = false;
    }
}

double Timer::elapsed_ms() const {
    auto end = is_running_ ? std::chrono::high_resolution_clock::now() : end_time_;
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start_time_);
    return duration.count() / 1000.0;
}

double Timer::elapsed_s() const {
    return elapsed_ms() / 1000.0;
}

// =============================================================================
// Verification Helper Functions
// =============================================================================

std::string verification_result_to_string(VerificationResult result) {
    switch (result) {
        case VerificationResult::PASS:    return "PASS";
        case VerificationResult::FAIL:    return "FAIL";
        case VerificationResult::UNKNOWN: return "UNKNOWN";
        case VerificationResult::TIMEOUT: return "TIMEOUT";
        case VerificationResult::ERROR:   return "ERROR";
        default:                          return "INVALID";
    }
}

void print_verification_summary(const VerificationSummary& summary) {
    std::cout << "\n╔════════════════════════════════════════════════════════════╗\n";
    std::cout << "║                  VERIFICATION SUMMARY                      ║\n";
    std::cout << "╠════════════════════════════════════════════════════════════╣\n";
    
    std::cout << "║  Total Properties: " << std::left << std::setw(39) 
              << summary.total_properties << " ║\n";
    std::cout << "║  Passed: " << std::left << std::setw(47) 
              << summary.passed_properties << " ║\n";
    std::cout << "║  Failed: " << std::left << std::setw(47) 
              << summary.failed_properties << " ║\n";
    std::cout << "║  Errors: " << std::left << std::setw(47) 
              << summary.error_properties << " ║\n";
    
    double total_time_s = summary.total_time_ms / 1000.0;
    std::cout << "║  Total Time: " << std::left << std::setw(43) 
              << (std::to_string(total_time_s) + "s") << " ║\n";
    
    std::cout << "╠════════════════════════════════════════════════════════════╣\n";
    
    // Safety properties
    if (!summary.safety_results.empty()) {
        std::cout << "║  Safety Properties:                                        ║\n";
        for (const auto& result : summary.safety_results) {
            std::string status = verification_result_to_string(result.result);
            std::string line = "║    " + result.property_name + ": " + status;
            std::cout << std::left << std::setw(63) << line << " ║\n";
        }
    }
    
    // Functional properties
    if (!summary.functional_results.empty()) {
        std::cout << "║  Functional Properties:                                    ║\n";
        for (const auto& result : summary.functional_results) {
            std::string status = verification_result_to_string(result.result);
            std::string line = "║    " + result.property_name + ": " + status;
            std::cout << std::left << std::setw(63) << line << " ║\n";
        }
    }
    
    std::cout << "╚════════════════════════════════════════════════════════════╝\n";
    
    // Overall result
    bool all_passed = (summary.failed_properties == 0 && summary.error_properties == 0);
    std::string overall_result = all_passed ? "✅ ALL PASSED" : "❌ SOME FAILED";
    std::cout << "\n🏁 OVERALL RESULT: " << overall_result << "\n\n";
}

void save_verification_report(const VerificationSummary& summary, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        LOG_ERROR("Failed to open report file: " + filename);
        return;
    }
    
    file << "XiangShan IBuffer ILA Verification Report\n";
    file << "=========================================\n\n";
    file << "Generated: " << get_timestamp() << "\n\n";
    
    file << "Summary:\n";
    file << "  Total Properties: " << summary.total_properties << "\n";
    file << "  Passed: " << summary.passed_properties << "\n";
    file << "  Failed: " << summary.failed_properties << "\n";
    file << "  Errors: " << summary.error_properties << "\n";
    file << "  Total Time: " << (summary.total_time_ms / 1000.0) << "s\n\n";
    
    // Detailed results
    file << "Detailed Results:\n\n";
    
    file << "Safety Properties:\n";
    for (const auto& result : summary.safety_results) {
        file << "  " << result.property_name << ": "
             << verification_result_to_string(result.result)
             << " (" << result.verification_time_ms << "ms";
        if (result.bmc_bound_used > 0) {
            file << ", bound=" << result.bmc_bound_used;
        }
        file << ")\n";
        if (!result.error_message.empty()) {
            file << "    Error: " << result.error_message << "\n";
        }
        if (!result.counterexample_file.empty()) {
            file << "    Counterexample: " << result.counterexample_file << "\n";
        }
    }
    
    file << "\nFunctional Properties:\n";
    for (const auto& result : summary.functional_results) {
        file << "  " << result.property_name << ": "
             << verification_result_to_string(result.result)
             << " (" << result.verification_time_ms << "ms";
        if (result.bmc_bound_used > 0) {
            file << ", bound=" << result.bmc_bound_used;
        }
        file << ")\n";
        if (!result.error_message.empty()) {
            file << "    Error: " << result.error_message << "\n";
        }
        if (!result.counterexample_file.empty()) {
            file << "    Counterexample: " << result.counterexample_file << "\n";
        }
    }
    
    file.close();
    LOG_INFO("Verification report saved to: " + filename);
}

// =============================================================================
// Random Test Generation Utilities
// =============================================================================

std::vector<uint32_t> generate_random_instructions(int count, uint32_t seed) {
    std::mt19937 rng(seed);
    std::uniform_int_distribution<uint32_t> dist(0, 0xFFFFFFFF);
    
    std::vector<uint32_t> instructions;
    instructions.reserve(count);
    
    for (int i = 0; i < count; ++i) {
        // Generate somewhat realistic instructions (simplified)
        uint32_t inst = dist(rng);
        // Ensure valid instruction encoding (simplified check)
        if ((inst & 0x3) == 0x3) {  // 32-bit instruction
            instructions.push_back(inst);
        } else {
            --i; // Retry
        }
    }
    
    return instructions;
}

std::vector<uint64_t> generate_random_pcs(int count, uint64_t base_pc, uint32_t seed) {
    std::mt19937 rng(seed + 1);
    std::uniform_int_distribution<uint32_t> offset_dist(0, 0xFFF);
    
    std::vector<uint64_t> pcs;
    pcs.reserve(count);
    
    uint64_t current_pc = base_pc;
    for (int i = 0; i < count; ++i) {
        pcs.push_back(current_pc);
        current_pc += 4; // Assume 4-byte aligned instructions
        if (offset_dist(rng) < 100) { // Occasionally add random offset
            current_pc += offset_dist(rng);
        }
    }
    
    return pcs;
}

} // namespace xiangshan_ila
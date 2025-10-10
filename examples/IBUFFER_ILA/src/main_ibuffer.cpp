/***************************************************************************************
* IBuffer ILA Verification Main Program
* 
* This program demonstrates how to use the IBuffer ILA model for formal verification
* using bounded model checking (BMC). It serves as an example of converting hardware
* designs from Chisel to ILA models for verification.
***************************************************************************************/

#include "ibuffer_ila_model.h"
#include "ibuffer_verification.h"
#include "ibuffer_utils.h"
#include <iostream>
#include <string>
#include <memory>

using namespace xiangshan_ila;

void printUsage(const char* program_name) {
    std::cout << "\n╔════════════════════════════════════════════════════════════╗\n";
    std::cout << "║            XIANGSHAN IBUFFER ILA VERIFICATION             ║\n";
    std::cout << "╠════════════════════════════════════════════════════════════╣\n";
    std::cout << "║                                                            ║\n";
    std::cout << "║  Formal verification of XiangShan IBuffer using ILA/BMC   ║\n";
    std::cout << "║  Converts Chisel hardware design to ILA abstraction       ║\n";
    std::cout << "║                                                            ║\n";
    std::cout << "║  Verification Categories:                                  ║\n";
    std::cout << "║    • Safety Properties (overflow, underflow, bounds)      ║\n";
    std::cout << "║    • Functional Properties (FIFO order, bypass)           ║\n";
    std::cout << "║    • Advanced Properties (data integrity, flow control)   ║\n";
    std::cout << "║    • Random Testing (corner cases)                        ║\n";
    std::cout << "║                                                            ║\n";
    std::cout << "╠════════════════════════════════════════════════════════════╣\n";
    std::cout << "║  Usage: " << program_name << " <mode> <bound> [options]             ║\n";
    std::cout << "║                                                            ║\n";
    std::cout << "║  Modes:                                                    ║\n";
    std::cout << "║    safety      - Verify safety properties only            ║\n";
    std::cout << "║    functional  - Verify functional properties only        ║\n";
    std::cout << "║    advanced    - Verify advanced properties only          ║\n";
    std::cout << "║    all         - Verify all properties                    ║\n";
    std::cout << "║    random      - Run random test generation               ║\n";
    std::cout << "║    test        - Run comprehensive test suite             ║\n";
    std::cout << "║    info        - Show model information                   ║\n";
    std::cout << "║                                                            ║\n";
    std::cout << "║  Options:                                                  ║\n";
    std::cout << "║    --verbose   - Enable verbose output                    ║\n";
    std::cout << "║    --quiet     - Reduce output verbosity                  ║\n";
    std::cout << "║    --no-trace  - Don't save counterexample traces         ║\n";
    std::cout << "║    --parallel  - Enable parallel verification             ║\n";
    std::cout << "║    --timeout N - Set timeout in seconds (default: 300)   ║\n";
    std::cout << "║                                                            ║\n";
    std::cout << "║  Examples:                                                 ║\n";
    std::cout << "║    " << program_name << " all 20                                     ║\n";
    std::cout << "║    " << program_name << " safety 15 --verbose                       ║\n";
    std::cout << "║    " << program_name << " random 10 --parallel                      ║\n";
    std::cout << "║    " << program_name << " info                                      ║\n";
    std::cout << "╚════════════════════════════════════════════════════════════╝\n\n";
}

void printModelInfo(std::shared_ptr<ilang::Ila> ila_model) {
    auto model_impl = std::make_unique<IBufferILAModel>("InfoModel");
    auto stats = model_impl->GetModelStats();
    
    std::cout << "🏗️  IBuffer ILA Model Information:\n";
    std::cout << "   ┌─────────────────────────────────────────────────────────┐\n";
    std::cout << "   │                  XiangShan IBuffer ILA                  │\n";
    std::cout << "   ├─────────────────────────────────────────────────────────┤\n";
    std::cout << "   │  Model Statistics:                                      │\n";
    std::cout << "   │    State Variables: " << std::left << std::setw(31) 
              << stats.num_states << " │\n";
    std::cout << "   │    Input Variables: " << std::left << std::setw(31) 
              << stats.num_inputs << " │\n";
    std::cout << "   │    Instructions: " << std::left << std::setw(34) 
              << stats.num_instructions << " │\n";
    std::cout << "   │    State Bits: " << std::left << std::setw(36) 
              << stats.state_bits << " │\n";
    std::cout << "   │    Input Bits: " << std::left << std::setw(36) 
              << stats.input_bits << " │\n";
    std::cout << "   ├─────────────────────────────────────────────────────────┤\n";
    std::cout << "   │  Configuration:                                         │\n";
    std::cout << "   │    Buffer Size: " << std::left << std::setw(35) 
              << IBUF_SIZE << " │\n";
    std::cout << "   │    Decode Width: " << std::left << std::setw(34) 
              << DECODE_WIDTH << " │\n";
    std::cout << "   │    Predict Width: " << std::left << std::setw(33) 
              << PREDICT_WIDTH << " │\n";
    std::cout << "   │    Number of Banks: " << std::left << std::setw(31) 
              << IBUF_NBANK << " │\n";
    std::cout << "   ├─────────────────────────────────────────────────────────┤\n";
    std::cout << "   │  State Variables:                                       │\n";
    std::cout << "   │    • buffer_content (instruction storage)              │\n";
    std::cout << "   │    • head_ptr, tail_ptr (queue pointers)               │\n";
    std::cout << "   │    • num_valid (valid entry counter)                   │\n";
    std::cout << "   │    • control flags (full/empty/allow_enq)              │\n";
    std::cout << "   │    • output_valid (decode interface)                   │\n";
    std::cout << "   ├─────────────────────────────────────────────────────────┤\n";
    std::cout << "   │  Instructions:                                          │\n";
    std::cout << "   │    • ENQUEUE (add instructions to buffer)              │\n";
    std::cout << "   │    • DEQUEUE (remove instructions from buffer)         │\n";
    std::cout << "   │    • BYPASS (direct pass-through when empty)           │\n";
    std::cout << "   │    • FLUSH (reset all state)                           │\n";
    std::cout << "   └─────────────────────────────────────────────────────────┘\n\n";
    
    std::cout << "🔍 Verification Properties:\n\n";
    std::cout << "📋 Safety Properties (7):\n";
    std::cout << "   ✓ Buffer Overflow Protection\n";
    std::cout << "   ✓ Buffer Underflow Prevention\n"; 
    std::cout << "   ✓ Pointer Bounds Checking\n";
    std::cout << "   ✓ Queue Consistency Invariants\n";
    std::cout << "   ✓ Output Validity Constraints\n";
    std::cout << "   ✓ State Machine Consistency\n";
    std::cout << "   ✓ Buffer Integrity Checking\n\n";
    
    std::cout << "⚙️  Functional Properties (5):\n";
    std::cout << "   ✓ FIFO Ordering Correctness\n";
    std::cout << "   ✓ Bypass Mechanism Accuracy\n";
    std::cout << "   ✓ Flush Operation Completeness\n";
    std::cout << "   ✓ Enqueue Operation Correctness\n";
    std::cout << "   ✓ Dequeue Operation Correctness\n\n";
    
    std::cout << "🔬 Advanced Properties (3):\n";
    std::cout << "   ✓ No Data Loss Guarantee\n";
    std::cout << "   ✓ No Data Corruption Protection\n";
    std::cout << "   ✓ Flow Control Correctness\n\n";
}

VerificationConfig parseOptions(int argc, char** argv, int& bound, std::string& mode) {
    VerificationConfig config;
    
    // Parse mode and bound
    if (argc >= 2) {
        mode = argv[1];
    }
    if (argc >= 3) {
        try {
            bound = std::stoi(argv[2]);
        } catch (const std::exception&) {
            bound = config.bmc_bound; // Use default
        }
    } else {
        bound = config.bmc_bound;
    }
    
    // Parse options
    for (int i = 3; i < argc; ++i) {
        std::string arg = argv[i];
        
        if (arg == "--verbose") {
            config.verbose = true;
            set_log_level(LogLevel::DEBUG);
        } else if (arg == "--quiet") {
            config.verbose = false;
            set_log_level(LogLevel::WARNING);
        } else if (arg == "--no-trace") {
            config.save_traces = false;
        } else if (arg == "--parallel") {
            config.parallel_verification = true;
        } else if (arg == "--timeout" && i + 1 < argc) {
            try {
                config.timeout_seconds = std::stoi(argv[i + 1]);
                ++i; // Skip next argument
            } catch (const std::exception&) {
                LOG_WARNING("Invalid timeout value, using default");
            }
        }
    }
    
    // Set effective bound
    config.bmc_bound = bound;
    
    return config;
}

bool runVerification(const std::string& mode, const VerificationConfig& config) {
    LOG_INFO("🚀 Initializing IBuffer ILA Model...");
    
    // Create IBuffer ILA model
    auto ila_model = CreateIBufferILA("XiangShan_IBuf_ILA");
    if (!ila_model) {
        LOG_ERROR("Failed to create ILA model");
        return false;
    }
    
    LOG_INFO("✅ ILA Model created successfully");
    
    auto model_impl = std::make_unique<IBufferILAModel>("StatsModel");
    auto stats = model_impl->GetModelStats();
    
    LOG_INFO("📊 Model Statistics:");
    LOG_INFO("   • State Variables: " + std::to_string(stats.num_states));
    LOG_INFO("   • Input Variables: " + std::to_string(stats.num_inputs));  
    LOG_INFO("   • Instructions: " + std::to_string(stats.num_instructions));
    
    // Create verifier
    IBufferBMCVerifier verifier(ila_model, config);
    
    VerificationSummary summary;
    Timer total_timer;
    total_timer.start();
    
    try {
        if (mode == "safety") {
            summary = verifier.VerifySafetyProperties();
        } else if (mode == "functional") {
            summary = verifier.VerifyFunctionalProperties();
        } else if (mode == "advanced") {
            summary = verifier.VerifyAdvancedProperties();
        } else if (mode == "all") {
            summary = verifier.VerifyAllProperties();
        } else if (mode == "random") {
            summary = verifier.RunRandomTests(10);
        } else if (mode == "test") {
            IBufferTestSuite test_suite(ila_model);
            summary = test_suite.RunAllTests();
        } else {
            LOG_ERROR("Unknown verification mode: " + mode);
            return false;
        }
        
        total_timer.stop();
        summary.total_time_ms = total_timer.elapsed_ms();
        
        // Print and save results
        print_verification_summary(summary);
        
        if (config.save_traces) {
            std::string report_filename = get_unique_filename("ibuffer_verification_report", "txt");
            save_verification_report(summary, report_filename);
        }
        
        // Success criteria
        bool success = (summary.failed_properties == 0 && summary.error_properties == 0);
        
        if (success) {
            LOG_INFO("🎉 Verification completed successfully!");
            LOG_INFO("✅ All " + std::to_string(summary.total_properties) + " properties verified.");
        } else {
            LOG_ERROR("💥 Verification encountered failures!");
            LOG_ERROR("❌ " + std::to_string(summary.failed_properties) + " properties failed, " +
                     std::to_string(summary.error_properties) + " had errors.");
        }
        
        return success;
        
    } catch (const std::exception& e) {
        total_timer.stop();
        LOG_ERROR("Verification failed with exception: " + std::string(e.what()));
        return false;
    }
}

int main(int argc, char** argv) {
    std::cout << "🎯 XiangShan IBuffer ILA Verification Tool v1.0.0\n";
    std::cout << std::string(60, '=') << "\n\n";
    
    // Handle info mode
    if (argc == 2 && std::string(argv[1]) == "info") {
        auto ila_model = CreateIBufferILA("InfoModel");
        printModelInfo(ila_model);
        return 0;
    }
    
    // Handle help or insufficient arguments
    if (argc < 2 || std::string(argv[1]) == "--help" || std::string(argv[1]) == "-h") {
        printUsage(argv[0]);
        return 1;
    }
    
    // Parse command line arguments
    std::string mode;
    int bound;
    VerificationConfig config = parseOptions(argc, argv, bound, mode);
    
    // Validate bound
    if (bound <= 0) {
        LOG_ERROR("Bound must be positive, got: " + std::to_string(bound));
        return 1;
    }
    
    if (bound > 100) {
        LOG_WARNING("Large bound (" + std::to_string(bound) + 
                   ") may result in very long verification times");
    }
    
    // Set up output directory
    if (!create_directory_if_not_exists(config.output_dir)) {
        LOG_WARNING("Failed to create output directory: " + config.output_dir);
    }
    
    // Run verification
    bool success = runVerification(mode, config);
    
    if (success) {
        std::cout << "\n📝 Next Steps:\n";
        std::cout << "   • Review any generated counterexamples in " << config.output_dir << "\n";
        std::cout << "   • Consider increasing BMC bound for deeper analysis\n";
        std::cout << "   • Extend model with additional properties\n";
        std::cout << "   • Compare with RTL simulation results\n\n";
        
        return 0;
    } else {
        std::cout << "\n🔧 Debugging Tips:\n";
        std::cout << "   • Check generated counterexample traces in " << config.output_dir << "\n";
        std::cout << "   • Verify ILA model correctness\n";  
        std::cout << "   • Review property specifications\n";
        std::cout << "   • Consider model refinement\n";
        std::cout << "   • Use '--verbose' for detailed output\n\n";
        
        return 1;
    }
}
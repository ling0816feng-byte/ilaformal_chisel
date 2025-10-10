// Main program for Chisel ILA Verification Framework
// Demonstrates formal verification of various Chisel designs using ILA models

#include "ilang/ilang++.h"
#include "z3++.h"
#include <iostream>
#include <string>
#include <memory>

#include "chisel_ila_framework.h"
#include "chisel_examples.h"

using namespace chisel_ila;

void printUsage(const char* program_name) {
    std::cout << "\n╔════════════════════════════════════════════════════╗\n";
    std::cout << "║           CHISEL ILA VERIFICATION FRAMEWORK       ║\n";
    std::cout << "╠════════════════════════════════════════════════════╣\n";
    std::cout << "║                                                    ║\n";
    std::cout << "║  A framework for formal verification of Chisel    ║\n";
    std::cout << "║  hardware designs using ILA and BMC               ║\n";
    std::cout << "║                                                    ║\n";
    std::cout << "║  Supported modules:                                ║\n";
    std::cout << "║    - FIFO (unprotected/protected)                 ║\n";
    std::cout << "║    - ALU (arithmetic logic unit)                  ║\n";
    std::cout << "║    - Custom modules (extensible)                  ║\n";
    std::cout << "║                                                    ║\n";
    std::cout << "╠════════════════════════════════════════════════════╣\n";
    std::cout << "║  Usage: " << program_name << " <module> <bound>              ║\n";
    std::cout << "║                                                    ║\n";
    std::cout << "║  Modules:                                          ║\n";
    std::cout << "║    fifo-unprotected  - Vulnerable FIFO design     ║\n";
    std::cout << "║    fifo-protected    - Safe FIFO with protection  ║\n";
    std::cout << "║    alu               - Simple ALU verification     ║\n";
    std::cout << "║    all               - Verify all modules         ║\n";
    std::cout << "║                                                    ║\n";
    std::cout << "║  Examples:                                         ║\n";
    std::cout << "║    " << program_name << " fifo-unprotected 20                   ║\n";
    std::cout << "║    " << program_name << " all 15                               ║\n";
    std::cout << "╚════════════════════════════════════════════════════╝\n\n";
}

bool verifyModule(const std::string& module_name, int bound) {
    std::shared_ptr<ChiselModule> module;
    
    if (module_name == "fifo-unprotected") {
        module = std::make_shared<ChiselFifoUnprotected>();
    } else if (module_name == "fifo-protected") {
        module = std::make_shared<ChiselFifoProtected>();
    } else if (module_name == "alu") {
        module = std::make_shared<ChiselALU>();
    } else {
        std::cerr << "❌ Unknown module: " << module_name << std::endl;
        return false;
    }
    
    // Configure verification
    VerificationConfig config;
    config.bmc_bound = bound;
    config.verbose = true;
    config.save_traces = true;
    
    // Run verification
    ChiselVerificationEngine engine(module, config);
    return engine.runVerification();
}

int main(int argc, char** argv) {
    if (argc != 3) {
        printUsage(argv[0]);
        return 1;
    }
    
    std::string module_name = argv[1];
    int bound;
    
    try {
        bound = std::stoi(argv[2]);
    } catch (const std::exception& e) {
        std::cerr << "❌ Invalid bound value: " << argv[2] << std::endl;
        return 1;
    }
    
    if (bound <= 0) {
        std::cerr << "❌ Bound must be positive, got: " << bound << std::endl;
        return 1;
    }
    
    bool success = true;
    
    if (module_name == "all") {
        std::cout << "\n🚀 RUNNING COMPREHENSIVE VERIFICATION SUITE\n";
        std::cout << "=============================================\n\n";
        
        std::vector<std::string> modules = {
            "fifo-unprotected", 
            "fifo-protected", 
            "alu"
        };
        
        for (const auto& mod : modules) {
            std::cout << "\n" << std::string(60, '=') << "\n";
            bool result = verifyModule(mod, bound);
            success = success && result;
        }
        
        std::cout << "\n" << std::string(60, '=') << "\n";
        std::cout << "🏁 COMPREHENSIVE VERIFICATION " 
                  << (success ? "COMPLETED ✅" : "FAILED ❌") << "\n";
        std::cout << std::string(60, '=') << "\n\n";
        
    } else {
        success = verifyModule(module_name, bound);
    }
    
    return success ? 0 : 1;
}
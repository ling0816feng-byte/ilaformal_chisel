// Main program for Chisel FIFO BMC verification
// This program demonstrates bounded model checking of Chisel-generated FIFO designs
// using ILA (Instruction-Level Abstraction) models

#include "ilang/ilang++.h"
#include "z3++.h"
#include <fstream>
#include <iostream>
#include <string>

using namespace ilang;

#include "chisel_ila_fifo.h"
#include "chisel_util.h"

/**
 * Parse command line arguments
 * 
 * @param argc Number of command line arguments
 * @param argv Array of command line argument strings
 * @param bnd Reference to store the parsed bound value
 */
void parseArguments(int argc, char **argv, int &bnd) {
  if (argc != 2) {
    std::cout << "=============================================" << std::endl;
    std::cout << "   Chisel FIFO BMC Verification Tool        " << std::endl;
    std::cout << "=============================================" << std::endl;
    std::cout << "   Purpose: Bounded Model Checking for      " << std::endl;
    std::cout << "            FIFO designs using ILA models   " << std::endl;
    std::cout << "                                             " << std::endl;
    std::cout << "   Verifies: Overflow & Underflow properties" << std::endl;
    std::cout << "   Models:   - ChiselFifoNoProtect          " << std::endl;
    std::cout << "             - ChiselFifo (with protection) " << std::endl;
    std::cout << "             - Pointer-based detection      " << std::endl;
    std::cout << "                                             " << std::endl;
    std::cout << "   Usage:  " << argv[0] << " <bound>" << std::endl;
    std::cout << "   Where:  <bound> is a positive integer    " << std::endl;
    std::cout << "           specifying BMC depth              " << std::endl;
    std::cout << "                                             " << std::endl;
    std::cout << "   Example: " << argv[0] << " 20             " << std::endl;
    std::cout << "=============================================" << std::endl;
    exit(1);
  }

  try {
    bnd = std::stoi(argv[1]);
  } catch (const std::exception& e) {
    std::cerr << "Error: Invalid bound value '" << argv[1] << "'" << std::endl;
    std::cerr << "The bound must be a positive integer." << std::endl;
    exit(1);
  }

  if (bnd <= 0) {
    std::cerr << "Error: Bound must be a positive integer (got " << bnd << ")" << std::endl;
    exit(1);
  }

  if (bnd > 1000) {
    std::cout << "Warning: Large bound value (" << bnd << ") may result in long verification times." << std::endl;
    std::cout << "Consider using a smaller bound for initial testing." << std::endl;
  }
}

/**
 * Print verification header with configuration info
 */
void printVerificationHeader(int bound) {
  std::cout << std::endl;
  std::cout << "╔═══════════════════════════════════════════════╗" << std::endl;
  std::cout << "║           CHISEL FIFO BMC VERIFICATION       ║" << std::endl;
  std::cout << "╠═══════════════════════════════════════════════╣" << std::endl;
  std::cout << "║  Configuration:                               ║" << std::endl;
  std::cout << "║    Data Width: " << DATA_WIDTH << " bits                        ║" << std::endl;
  std::cout << "║    FIFO Depth: " << FIFO_SIZE << " elements                   ║" << std::endl;
  std::cout << "║    BMC Bound:  " << bound << " steps                      ║" << std::endl;
  std::cout << "║                                               ║" << std::endl;
  std::cout << "║  Verification Strategy:                       ║" << std::endl;
  std::cout << "║    1. Overflow detection                      ║" << std::endl;
  std::cout << "║    2. Underflow detection                     ║" << std::endl;
  std::cout << "║    3. Counter consistency (where applicable)  ║" << std::endl;
  std::cout << "╚═══════════════════════════════════════════════╝" << std::endl;
  std::cout << std::endl;
}

/**
 * Print summary of all verification results
 */
void printVerificationSummary(bool unprotected_result, bool protected_result, bool pointer_result) {
  std::cout << std::endl;
  std::cout << "╔═══════════════════════════════════════════════╗" << std::endl;
  std::cout << "║              VERIFICATION SUMMARY            ║" << std::endl;
  std::cout << "╠═══════════════════════════════════════════════╣" << std::endl;
  std::cout << "║                                               ║" << std::endl;
  std::cout << "║  ChiselFifoNoProtect: " << (unprotected_result ? "✓ PASS     " : "✗ FAIL     ") << "║" << std::endl;
  std::cout << "║  ChiselFifo:          " << (protected_result ? "✓ PASS     " : "✗ FAIL     ") << "║" << std::endl;
  std::cout << "║  PointerBased:        " << (pointer_result ? "✓ PASS     " : "✗ FAIL     ") << "║" << std::endl;
  std::cout << "║                                               ║" << std::endl;
  
  if (unprotected_result && protected_result && pointer_result) {
    std::cout << "║  Overall Result: ✓ ALL TESTS PASSED          ║" << std::endl;
  } else {
    std::cout << "║  Overall Result: ✗ SOME TESTS FAILED         ║" << std::endl;
  }
  
  std::cout << "║                                               ║" << std::endl;
  std::cout << "║  Note: Failures in unprotected FIFO are      ║" << std::endl;
  std::cout << "║        expected and demonstrate the need      ║" << std::endl;
  std::cout << "║        for protection mechanisms.             ║" << std::endl;
  std::cout << "╚═══════════════════════════════════════════════╝" << std::endl;
  std::cout << std::endl;
}

/**
 * Main function - orchestrates the entire verification process
 */
int main(int argc, char **argv) {
  int bound;
  parseArguments(argc, argv, bound);

  // ILA abstract model verification
  printVerificationHeader(bound);  bool all_successful = true;
  bool unprotected_result = false;
  bool protected_result = false; 
  bool pointer_result = false;

  try {
    std::cout << "Constructing ILA models..." << std::endl;
    
    // Create ILA models for different Chisel FIFO variants
    auto chisel_fifo_unprotected = chisel_fifo_no_protect("ChiselFifoNoProtect");
    std::cout << "✓ ILA constructed for " << chisel_fifo_unprotected.name() << std::endl;
    
    auto chisel_fifo_protected = chisel_fifo_w_protect("ChiselFifo");  
    std::cout << "✓ ILA constructed for " << chisel_fifo_protected.name() << std::endl;
    
    auto chisel_fifo_pointer = chisel_fifo_ptr_based("PointerBasedFifo");
    std::cout << "✓ ILA constructed for " << chisel_fifo_pointer.name() << std::endl;
    
    std::cout << std::endl;

    // Verify unprotected FIFO (expect failures for demonstration)
    std::cout << "🔍 VERIFYING: " << chisel_fifo_unprotected.name() << std::endl;
    unprotected_result = VerifyChiselFifo(chisel_fifo_unprotected, bound + 1, false);
    if (!unprotected_result) {
      std::cout << "⚠️  Expected result: Unprotected FIFO shows overflow/underflow vulnerabilities" << std::endl;
    }
    std::cout << std::endl;

    // Verify protected FIFO (should pass all tests)
    std::cout << "🔍 VERIFYING: " << chisel_fifo_protected.name() << std::endl;
    protected_result = VerifyChiselFifo(chisel_fifo_protected, bound + 1, true);
    if (protected_result) {
      std::cout << "✅ Excellent: Protected FIFO prevents overflow/underflow conditions" << std::endl;
    }
    std::cout << std::endl;

    // Verify pointer-based FIFO (should also pass)
    std::cout << "🔍 VERIFYING: " << chisel_fifo_pointer.name() << std::endl;
    pointer_result = VerifyChiselFifo(chisel_fifo_pointer, bound + 1, false);
    if (pointer_result) {
      std::cout << "✅ Great: Pointer-based protection is effective" << std::endl;
    }
    std::cout << std::endl;

  } catch (const std::exception& e) {
    std::cerr << "❌ Unexpected error during verification: " << e.what() << std::endl;
    all_successful = false;
  } catch (...) {
    std::cerr << "❌ Unknown error occurred during verification" << std::endl;
    all_successful = false;
  }

  // Print comprehensive summary
  printVerificationSummary(unprotected_result, protected_result, pointer_result);

  // Provide guidance on interpreting results
  std::cout << "📝 INTERPRETATION GUIDE:" << std::endl;
  std::cout << "   • Unprotected FIFO failures demonstrate real design vulnerabilities" << std::endl;
  std::cout << "   • Protected FIFO passes show that safety mechanisms work correctly" << std::endl;
  std::cout << "   • Trace files (*.trace) contain counterexamples for failed cases" << std::endl;
  std::cout << "   • Use these results to validate Chisel RTL against ILA specifications" << std::endl;
  std::cout << std::endl;

  std::cout << "🎯 NEXT STEPS:" << std::endl;
  std::cout << "   1. Examine generated trace files for failure analysis" << std::endl;
  std::cout << "   2. Compare ILA models with generated Verilog (chisel/generated/)" << std::endl;
  std::cout << "   3. Run Chisel simulation tests to validate hardware behavior" << std::endl;
  std::cout << "   4. Consider extending verification with additional properties" << std::endl;
  std::cout << std::endl;

  std::cout << "Verification completed!" << std::endl;
  return all_successful ? 0 : 1;
}
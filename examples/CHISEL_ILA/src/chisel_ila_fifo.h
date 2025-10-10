// ILA model definitions for Chisel FIFO designs
// This file defines the ILA models corresponding to the Chisel FIFO implementations
// It provides both protected and unprotected versions for BMC verification

#ifndef CHISEL_ILA_FIFO_H
#define CHISEL_ILA_FIFO_H

#include "ilang/ilang++.h"

using namespace ilang;

// Configuration constants - matching Chisel implementation
#define DATA_WIDTH 8      // Width of each data element (8 bits)
#define FIFO_SIZE 16      // FIFO depth (16 elements)
#define FIFO_IDX_WIDTH 4  // Address width (log2(16) = 4 bits)

/**
 * Create ILA model for Chisel FIFO without protection
 * This models the ChiselFifoNoProtect behavior where overflow/underflow can occur
 * 
 * @param fifo_name Name identifier for the ILA model
 * @return ILA model object representing the unprotected FIFO
 */
Ila chisel_fifo_no_protect(const std::string& fifo_name) {
  Ila m(fifo_name);

  // Input signals - matching Chisel IO interface
  auto w_en_in    = m.NewBoolInput("w_en_in");           // Write enable input
  auto r_en_in    = m.NewBoolInput("r_en_in");           // Read enable input  
  auto w_data_in  = m.NewBvInput("w_data_in", DATA_WIDTH); // Write data input

  // Output signals
  auto r_data_out = m.NewBvState("r_data_out", DATA_WIDTH); // Read data output

  // Internal state variables - matching Chisel register declarations
  auto rptr    = m.NewBvState("rptr", FIFO_IDX_WIDTH + 1);  // Read pointer (5 bits)
  auto wptr    = m.NewBvState("wptr", FIFO_IDX_WIDTH + 1);  // Write pointer (5 bits)
  auto storage = m.NewMemState("storage", FIFO_IDX_WIDTH, DATA_WIDTH); // Memory array

  // Initial conditions - matching Chisel RegInit(0.U)
  m.AddInit(rptr == 0);
  m.AddInit(wptr == 0);

  // Enqueue instruction - models Chisel write logic
  {
    auto instr = m.NewInstr("Enqueue");
    
    // Decode condition: only write enable (NO protection)
    instr.SetDecode(w_en_in);
    
    // Update operations - matching Chisel when(io.w_en_in) block
    instr.SetUpdate(storage, Store(storage, wptr(FIFO_IDX_WIDTH-1,0), w_data_in));
    instr.SetUpdate(wptr, wptr + 1);
  }

  // Dequeue instruction - models Chisel read logic  
  {
    auto instr = m.NewInstr("Dequeue");
    
    // Decode condition: only read enable (NO protection)
    instr.SetDecode(r_en_in);
    
    // Update operations - matching Chisel when(io.r_en_in) block
    instr.SetUpdate(r_data_out, Load(storage, rptr(FIFO_IDX_WIDTH-1,0)));
    instr.SetUpdate(rptr, rptr + 1);
  }

  return m;
}

/**
 * Create ILA model for Chisel FIFO with protection
 * This models the ChiselFifo behavior with overflow/underflow protection
 * 
 * @param fifo_name Name identifier for the ILA model
 * @return ILA model object representing the protected FIFO
 */
Ila chisel_fifo_w_protect(const std::string& fifo_name) {
  Ila m(fifo_name);

  // Input signals - identical interface
  auto w_en_in    = m.NewBoolInput("w_en_in");
  auto r_en_in    = m.NewBoolInput("r_en_in");
  auto w_data_in  = m.NewBvInput("w_data_in", DATA_WIDTH);

  // Output signals
  auto r_data_out = m.NewBvState("r_data_out", DATA_WIDTH);

  // Internal state variables
  auto rptr    = m.NewBvState("rptr", FIFO_IDX_WIDTH + 1);
  auto wptr    = m.NewBvState("wptr", FIFO_IDX_WIDTH + 1);
  auto storage = m.NewMemState("storage", FIFO_IDX_WIDTH, DATA_WIDTH);
  auto count   = m.NewBvState("count", FIFO_IDX_WIDTH + 1); // Element counter

  // Initial conditions - matching Chisel RegInit values
  m.AddInit(rptr == 0);
  m.AddInit(wptr == 0);
  m.AddInit(count == 0);

  // Protected Enqueue instruction
  {
    auto instr = m.NewInstr("Enqueue");
    
    // Decode condition: write enable AND not full
    // Models Chisel: when(io.w_en_in && !fifo_full)
    instr.SetDecode(w_en_in & (count < FIFO_SIZE));
    
    // Update operations - matching Chisel protected write block
    instr.SetUpdate(storage, Store(storage, wptr(FIFO_IDX_WIDTH-1,0), w_data_in));
    instr.SetUpdate(wptr, wptr + 1);
    instr.SetUpdate(count, count + 1); // Increment element count
  }

  // Protected Dequeue instruction
  {
    auto instr = m.NewInstr("Dequeue");
    
    // Decode condition: read enable AND not empty  
    // Models Chisel: when(io.r_en_in && !fifo_empty)
    instr.SetDecode(r_en_in & (count != 0));
    
    // Update operations - matching Chisel protected read block
    instr.SetUpdate(r_data_out, Load(storage, rptr(FIFO_IDX_WIDTH-1,0)));
    instr.SetUpdate(rptr, rptr + 1);
    instr.SetUpdate(count, count - 1); // Decrement element count
  }

  return m;
}

/**
 * Alternative ILA model using pointer-based full/empty detection
 * This matches the Chisel implementation that uses pointer comparison
 * instead of explicit counters for status flags
 */
Ila chisel_fifo_ptr_based(const std::string& fifo_name) {
  Ila m(fifo_name);

  // Input/Output interface - same as other versions
  auto w_en_in    = m.NewBoolInput("w_en_in");
  auto r_en_in    = m.NewBoolInput("r_en_in");
  auto w_data_in  = m.NewBvInput("w_data_in", DATA_WIDTH);
  auto r_data_out = m.NewBvState("r_data_out", DATA_WIDTH);

  // State variables
  auto rptr    = m.NewBvState("rptr", FIFO_IDX_WIDTH + 1);
  auto wptr    = m.NewBvState("wptr", FIFO_IDX_WIDTH + 1);
  auto storage = m.NewMemState("storage", FIFO_IDX_WIDTH, DATA_WIDTH);

  // Initial conditions
  m.AddInit(rptr == 0);
  m.AddInit(wptr == 0);

  // Derive full/empty conditions using pointer comparison
  // Full: lower bits equal, upper bits different (matching Chisel logic)
  auto fifo_full = (wptr(FIFO_IDX_WIDTH-1,0) == rptr(FIFO_IDX_WIDTH-1,0)) &
                   (wptr(FIFO_IDX_WIDTH) != rptr(FIFO_IDX_WIDTH));
  
  // Empty: all bits equal
  auto fifo_empty = (wptr == rptr);

  // Protected Enqueue with pointer-based full detection
  {
    auto instr = m.NewInstr("Enqueue");
    instr.SetDecode(w_en_in & (!fifo_full));
    instr.SetUpdate(storage, Store(storage, wptr(FIFO_IDX_WIDTH-1,0), w_data_in));
    instr.SetUpdate(wptr, wptr + 1);
  }

  // Protected Dequeue with pointer-based empty detection
  {
    auto instr = m.NewInstr("Dequeue");
    instr.SetDecode(r_en_in & (!fifo_empty));
    instr.SetUpdate(r_data_out, Load(storage, rptr(FIFO_IDX_WIDTH-1,0)));
    instr.SetUpdate(rptr, rptr + 1);
  }

  return m;
}

#endif // CHISEL_ILA_FIFO_H
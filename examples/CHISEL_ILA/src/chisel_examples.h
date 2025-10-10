// Example Chisel FIFO implementations using the ILA verification framework
// This file demonstrates how to use the framework for different FIFO designs

#ifndef CHISEL_FIFO_EXAMPLES_H
#define CHISEL_FIFO_EXAMPLES_H

#include "chisel_ila_framework.h"
#include <iomanip>

using namespace chisel_ila;

// Configuration constants
#define FIFO_DATA_WIDTH 8
#define FIFO_DEPTH 16
#define FIFO_ADDR_WIDTH 4

/**
 * Unprotected FIFO - demonstrates vulnerability detection
 */
class ChiselFifoUnprotected : public ChiselModule {
public:
    std::string getModuleName() const override {
        return "ChiselFifoUnprotected";
    }
    
    std::vector<IOPort> getIOPorts() const override {
        return {
            {"w_en_in", "input", 1, "Bool"},
            {"r_en_in", "input", 1, "Bool"},
            {"w_data_in", "input", FIFO_DATA_WIDTH, "UInt"},
            {"r_data_out", "output", FIFO_DATA_WIDTH, "UInt"}
        };
    }
    
    std::vector<StateReg> getStateRegs() const override {
        return {
            {"rptr", FIFO_ADDR_WIDTH + 1, 0, "UInt"},
            {"wptr", FIFO_ADDR_WIDTH + 1, 0, "UInt"},
            {"r_data_out", FIFO_DATA_WIDTH, 0, "UInt"}
        };
    }
    
    std::vector<Memory> getMemories() const override {
        return {
            {"storage", FIFO_ADDR_WIDTH, FIFO_DATA_WIDTH}
        };
    }
    
    void defineInstructions(Ila& ila) const override {
        // Get references to inputs and states
        auto w_en_in = ila.input("w_en_in");
        auto r_en_in = ila.input("r_en_in");
        auto w_data_in = ila.input("w_data_in");
        
        auto wptr = ila.state("wptr");
        auto rptr = ila.state("rptr");
        auto storage = ila.state("storage");
        auto r_data_out = ila.state("r_data_out");
        
        // Enqueue instruction (no protection - can overflow)
        {
            auto instr = ila.NewInstr("Enqueue");
            instr.SetDecode(w_en_in); // Always execute when enabled
            instr.SetUpdate(storage, Store(storage, wptr(FIFO_ADDR_WIDTH-1,0), w_data_in));
            instr.SetUpdate(wptr, wptr + 1);
        }
        
        // Dequeue instruction (no protection - can underflow)
        {
            auto instr = ila.NewInstr("Dequeue");
            instr.SetDecode(r_en_in); // Always execute when enabled
            instr.SetUpdate(r_data_out, Load(storage, rptr(FIFO_ADDR_WIDTH-1,0)));
            instr.SetUpdate(rptr, rptr + 1);
        }
    }
    
    std::vector<std::pair<std::string, ExprRef>> getVerificationProperties(const Ila& ila) const override {
        auto wptr = ila.state("wptr");
        auto rptr = ila.state("rptr");
        
        // Define overflow/underflow conditions
        auto fifo_full = (wptr(FIFO_ADDR_WIDTH-1,0) == rptr(FIFO_ADDR_WIDTH-1,0)) &
                        (wptr(FIFO_ADDR_WIDTH) != rptr(FIFO_ADDR_WIDTH));
        auto fifo_empty = (wptr == rptr);
        
        auto w_en_in = ila.input("w_en_in");
        auto r_en_in = ila.input("r_en_in");
        
        return {
            {"no_overflow", !(fifo_full & w_en_in)},
            {"no_underflow", !(fifo_empty & r_en_in)}
        };
    }
};

/**
 * Protected FIFO with counter-based protection
 */
class ChiselFifoProtected : public ChiselModule {
public:
    std::string getModuleName() const override {
        return "ChiselFifoProtected";
    }
    
    std::vector<IOPort> getIOPorts() const override {
        return {
            {"w_en_in", "input", 1, "Bool"},
            {"r_en_in", "input", 1, "Bool"},
            {"w_data_in", "input", FIFO_DATA_WIDTH, "UInt"},
            {"r_data_out", "output", FIFO_DATA_WIDTH, "UInt"},
            {"full", "output", 1, "Bool"},
            {"empty", "output", 1, "Bool"}
        };
    }
    
    std::vector<StateReg> getStateRegs() const override {
        return {
            {"rptr", FIFO_ADDR_WIDTH + 1, 0, "UInt"},
            {"wptr", FIFO_ADDR_WIDTH + 1, 0, "UInt"},
            {"count", FIFO_ADDR_WIDTH + 1, 0, "UInt"},
            {"r_data_out", FIFO_DATA_WIDTH, 0, "UInt"},
            {"full", 1, 0, "Bool"},
            {"empty", 1, 1, "Bool"} // Initially empty
        };
    }
    
    std::vector<Memory> getMemories() const override {
        return {
            {"storage", FIFO_ADDR_WIDTH, FIFO_DATA_WIDTH}
        };
    }
    
    void defineInstructions(Ila& ila) const override {
        auto w_en_in = ila.input("w_en_in");
        auto r_en_in = ila.input("r_en_in");
        auto w_data_in = ila.input("w_data_in");
        
        auto wptr = ila.state("wptr");
        auto rptr = ila.state("rptr");
        auto count = ila.state("count");
        auto storage = ila.state("storage");
        auto r_data_out = ila.state("r_data_out");
        auto full = ila.state("full");
        auto empty = ila.state("empty");
        
        // Protected Enqueue instruction
        {
            auto instr = ila.NewInstr("Enqueue");
            instr.SetDecode(w_en_in & (count < FIFO_DEPTH)); // Check not full
            instr.SetUpdate(storage, Store(storage, wptr(FIFO_ADDR_WIDTH-1,0), w_data_in));
            instr.SetUpdate(wptr, wptr + 1);
            instr.SetUpdate(count, count + 1);
            instr.SetUpdate(full, (count + 1) == FIFO_DEPTH);
            instr.SetUpdate(empty, BoolConst(false));
        }
        
        // Protected Dequeue instruction
        {
            auto instr = ila.NewInstr("Dequeue");
            instr.SetDecode(r_en_in & (count != 0)); // Check not empty
            instr.SetUpdate(r_data_out, Load(storage, rptr(FIFO_ADDR_WIDTH-1,0)));
            instr.SetUpdate(rptr, rptr + 1);
            instr.SetUpdate(count, count - 1);
            instr.SetUpdate(empty, (count - 1) == 0);
            instr.SetUpdate(full, BoolConst(false));
        }
    }
    
    std::vector<std::pair<std::string, ExprRef>> getVerificationProperties(const Ila& ila) const override {
        auto count = ila.state("count");
        auto full = ila.state("full");
        auto empty = ila.state("empty");
        auto w_en_in = ila.input("w_en_in");
        auto r_en_in = ila.input("r_en_in");
        
        return {
            {"safety_no_overflow", !((count == FIFO_DEPTH) & w_en_in)},
            {"safety_no_underflow", !((count == 0) & r_en_in)},
            {"full_flag_correctness", full == (count == FIFO_DEPTH)},
            {"empty_flag_correctness", empty == (count == 0)},
            {"count_bounds", (count >= 0) & (count <= FIFO_DEPTH)}
        };
    }
};

/**
 * ALU Example - demonstrates framework with different type of module
 */
class ChiselALU : public ChiselModule {
public:
    std::string getModuleName() const override {
        return "ChiselALU";
    }
    
    std::vector<IOPort> getIOPorts() const override {
        return {
            {"a", "input", 8, "UInt"},
            {"b", "input", 8, "UInt"},
            {"op", "input", 3, "UInt"},
            {"result", "output", 8, "UInt"},
            {"valid", "output", 1, "Bool"}
        };
    }
    
    std::vector<StateReg> getStateRegs() const override {
        return {
            {"result", 8, 0, "UInt"},
            {"valid", 1, 0, "Bool"}
        };
    }
    
    std::vector<Memory> getMemories() const override {
        return {}; // No memories
    }
    
    void defineInstructions(Ila& ila) const override {
        auto a = ila.input("a");
        auto b = ila.input("b");
        auto op = ila.input("op");
        auto result = ila.state("result");
        auto valid = ila.state("valid");
        
        // ADD operation
        {
            auto instr = ila.NewInstr("ADD");
            instr.SetDecode(op == 0);
            instr.SetUpdate(result, a + b);
            instr.SetUpdate(valid, BoolConst(true));
        }
        
        // SUB operation
        {
            auto instr = ila.NewInstr("SUB");
            instr.SetDecode(op == 1);
            instr.SetUpdate(result, a - b);
            instr.SetUpdate(valid, BoolConst(true));
        }
        
        // AND operation
        {
            auto instr = ila.NewInstr("AND");
            instr.SetDecode(op == 2);
            instr.SetUpdate(result, a & b);
            instr.SetUpdate(valid, BoolConst(true));
        }
        
        // OR operation
        {
            auto instr = ila.NewInstr("OR");
            instr.SetDecode(op == 3);
            instr.SetUpdate(result, a | b);
            instr.SetUpdate(valid, BoolConst(true));
        }
        
        // Invalid operation
        {
            auto instr = ila.NewInstr("INVALID");
            instr.SetDecode(op > 3);
            instr.SetUpdate(result, BvConst(0, 8));
            instr.SetUpdate(valid, BoolConst(false));
        }
    }
    
    std::vector<std::pair<std::string, ExprRef>> getVerificationProperties(const Ila& ila) const override {
        auto a = ila.input("a");
        auto b = ila.input("b");
        auto op = ila.input("op");
        auto result = ila.state("result");
        auto valid = ila.state("valid");
        
        return {
            {"valid_operations", (op <= 3) | (!valid)},
            {"invalid_operations", (op > 3) | valid},
            {"add_correctness", (op != 0) | (result == (a + b))},
            {"sub_correctness", (op != 1) | (result == (a - b))}
        };
    }
};

} // namespace chisel_ila

#endif // CHISEL_FIFO_EXAMPLES_H
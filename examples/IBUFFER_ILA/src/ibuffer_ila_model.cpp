/***************************************************************************************
* IBuffer ILA Model Implementation for XiangShan Processor
* 
* This file implements the ILA model for the IBuffer module from XiangShan processor.
* The model abstracts the instruction buffer behavior at instruction level for 
* formal verification using BMC.
***************************************************************************************/

#include "ibuffer_ila_model.h"
#include "ibuffer_utils.h"
#include <iostream>
#include <cassert>

using namespace ilang;

namespace xiangshan_ila {

IBufferILAModel::IBufferILAModel(const std::string& model_name) 
    : model_name_(model_name) {
    
    // Create ILA model
    ila_model_ = std::make_shared<Ila>(model_name);
    
    // Build the model - 按固定顺序构建
    DefineInputs();           // 1. 定义输入接口
    DefineStateVariables();   // 2. 定义状态空间
    DefineHelperFunctions();  // 3. 定义辅助函数
    DefineInstructions();     // 4. 定义指令集
    DefineInitialState();     // 5. 定义初始状态
    
    LOG_INFO("IBuffer ILA Model '" + model_name + "' created successfully!");
}

void IBufferILAModel::DefineInputs() {
    // Input control signals
    input_valid_ = ila_model_->NewBvInput("input_valid", PREDICT_WIDTH);
    input_enable_ = ila_model_->NewBvInput("input_enable", PREDICT_WIDTH);
    decode_ready_ = ila_model_->NewBoolInput("decode_ready");
    flush_signal_ = ila_model_->NewBoolInput("flush_signal");
    
    // Input data arrays - simplified to essential fields
    input_instructions_ = ila_model_->NewMemInput("input_instructions", 
                                                 log2_ceil(PREDICT_WIDTH), INST_WIDTH);
    input_pcs_ = ila_model_->NewMemInput("input_pcs", 
                                        log2_ceil(PREDICT_WIDTH), PC_WIDTH);
    
    LOG_DEBUG("Defined IBuffer input interfaces");
}

void IBufferILAModel::DefineStateVariables() {
    // Buffer content as memory (simplified entry format)
    // Entry format: [instruction(32) | pc(39) | flags(8)] = 79 bits
    constexpr int ENTRY_WIDTH = INST_WIDTH + PC_WIDTH + 8;
    buffer_content_ = ila_model_->NewMemState("buffer_content", 
                                             log2_ceil(IBUF_SIZE), 
                                             ENTRY_WIDTH);
    
    // Pointer management
    head_ptr_ = ila_model_->NewBvState("head_ptr", log2_ceil(IBUF_SIZE));
    tail_ptr_ = ila_model_->NewBvState("tail_ptr", log2_ceil(IBUF_SIZE));
    num_valid_ = ila_model_->NewBvState("num_valid", log2_ceil(IBUF_SIZE + 1));
    
    // Control flags
    allow_enq_ = ila_model_->NewBoolState("allow_enq");
    buffer_full_ = ila_model_->NewBoolState("buffer_full");
    buffer_empty_ = ila_model_->NewBoolState("buffer_empty");
    bypass_mode_ = ila_model_->NewBoolState("bypass_mode");
    
    // Output states
    output_valid_ = ila_model_->NewBvState("output_valid", DECODE_WIDTH);
    output_instructions_ = ila_model_->NewMemState("output_instructions",
                                                  log2_ceil(DECODE_WIDTH), INST_WIDTH);
    output_pcs_ = ila_model_->NewMemState("output_pcs",
                                         log2_ceil(DECODE_WIDTH), PC_WIDTH);
    output_ready_ = ila_model_->NewBoolState("output_ready");
    
    LOG_DEBUG("Defined IBuffer state variables");
}

void IBufferILAModel::DefineInitialState() {
    // Initial state
    ila_model_->SetInit(head_ptr_, BvConst(0, log2_ceil(IBUF_SIZE)));
    ila_model_->SetInit(tail_ptr_, BvConst(0, log2_ceil(IBUF_SIZE)));
    ila_model_->SetInit(num_valid_, BvConst(0, log2_ceil(IBUF_SIZE + 1)));
    ila_model_->SetInit(allow_enq_, BoolConst(true));
    ila_model_->SetInit(buffer_full_, BoolConst(false));
    ila_model_->SetInit(buffer_empty_, BoolConst(true));
    ila_model_->SetInit(bypass_mode_, BoolConst(false));
    ila_model_->SetInit(output_valid_, BvConst(0, DECODE_WIDTH));
    ila_model_->SetInit(output_ready_, BoolConst(true));
    
    LOG_DEBUG("Defined IBuffer initial state");
}

void IBufferILAModel::DefineHelperFunctions() {
    // Helper expressions for common conditions
    auto buffer_space_available = Ult(num_valid_, BvConst(IBUF_SIZE - PREDICT_WIDTH, log2_ceil(IBUF_SIZE + 1)));
    auto can_enqueue = And(allow_enq_, buffer_space_available);
    auto can_dequeue = And(!buffer_empty_, decode_ready_);
    auto can_bypass = And(buffer_empty_, decode_ready_);
    
    LOG_DEBUG("Defined helper functions for IBuffer operations");
}

void IBufferILAModel::DefineInstructions() {
    DefineEnqueueInstruction();
    DefineDequeueInstruction();
    DefineBypassInstruction();
    DefineFlushInstruction();
    
    LOG_DEBUG("Defined all IBuffer instructions");
}

void IBufferILAModel::DefineEnqueueInstruction() {
    // ENQUEUE instruction: Add instructions to buffer
    auto enq_instr = ila_model_->NewInstr("ENQUEUE");
    
    // Decode condition: input valid, enabled, and buffer can accept
    auto input_has_valid = (input_valid_ != BvConst(0, PREDICT_WIDTH));
    auto input_has_enabled = (input_enable_ != BvConst(0, PREDICT_WIDTH));
    auto buffer_not_full = !buffer_full_;
    auto no_flush = !flush_signal_;
    auto can_enqueue = And(And(input_has_valid, input_has_enabled), 
                          And(buffer_not_full, And(allow_enq_, no_flush)));
    
    enq_instr.SetDecode(can_enqueue);
    
    // Count number of valid and enabled inputs
    auto valid_and_enabled = input_valid_ & input_enable_;
    auto num_input_valid = PopCount(valid_and_enabled);
    
    // Calculate new pointers (simplified - handle only first instruction)
    auto new_tail = (tail_ptr_ + 1.U) % BvConst(IBUF_SIZE, log2_ceil(IBUF_SIZE));
    auto new_num_valid = num_valid_ + 1.U;
    
    // State updates
    enq_instr.SetUpdate(tail_ptr_, new_tail);
    enq_instr.SetUpdate(num_valid_, new_num_valid);
    
    // Update buffer content - store first valid instruction
    auto first_valid_idx = PriorityEncoder(valid_and_enabled);
    auto first_inst = Load(input_instructions_, first_valid_idx);
    auto first_pc = Load(input_pcs_, first_valid_idx);
    auto entry_flags = BvConst(0, 8); // Simplified flags
    auto entry_data = Concat(Concat(first_inst, first_pc), entry_flags);
    
    enq_instr.SetUpdate(buffer_content_, Store(buffer_content_, tail_ptr_, entry_data));
    
    // Update flags
    auto will_be_full = Uge(new_num_valid, BvConst(IBUF_SIZE - PREDICT_WIDTH, log2_ceil(IBUF_SIZE + 1)));
    enq_instr.SetUpdate(buffer_full_, will_be_full);
    enq_instr.SetUpdate(buffer_empty_, BoolConst(false));
    enq_instr.SetUpdate(allow_enq_, !will_be_full);
    enq_instr.SetUpdate(bypass_mode_, BoolConst(false));
    
    LOG_DEBUG("Defined ENQUEUE instruction");
}

void IBufferILAModel::DefineDequeueInstruction() {
    // DEQUEUE instruction: Remove instructions from buffer
    auto deq_instr = ila_model_->NewInstr("DEQUEUE");
    
    // Decode condition: buffer not empty, decode ready, no bypass, no flush
    auto can_dequeue = And(And(!buffer_empty_, decode_ready_), 
                          And(!bypass_mode_, !flush_signal_));
    deq_instr.SetDecode(can_dequeue);
    
    // Determine how many to dequeue (simplified - dequeue one)
    auto new_head = (head_ptr_ + 1.U) % BvConst(IBUF_SIZE, log2_ceil(IBUF_SIZE));
    auto new_num_valid = num_valid_ - 1.U;
    
    // State updates
    deq_instr.SetUpdate(head_ptr_, new_head);
    deq_instr.SetUpdate(num_valid_, new_num_valid);
    
    // Output the dequeued instruction
    auto entry = Load(buffer_content_, head_ptr_);
    auto inst = Extract(entry, INST_WIDTH - 1, 0);
    auto pc = Extract(entry, INST_WIDTH + PC_WIDTH - 1, INST_WIDTH);
    
    deq_instr.SetUpdate(output_instructions_, Store(output_instructions_, BvConst(0, log2_ceil(DECODE_WIDTH)), inst));
    deq_instr.SetUpdate(output_pcs_, Store(output_pcs_, BvConst(0, log2_ceil(DECODE_WIDTH)), pc));
    deq_instr.SetUpdate(output_valid_, BvConst(1, DECODE_WIDTH));
    
    // Update flags
    auto will_be_empty = (new_num_valid == BvConst(0, log2_ceil(IBUF_SIZE + 1)));
    deq_instr.SetUpdate(buffer_empty_, will_be_empty);
    deq_instr.SetUpdate(buffer_full_, BoolConst(false));
    deq_instr.SetUpdate(allow_enq_, BoolConst(true));
    
    LOG_DEBUG("Defined DEQUEUE instruction");
}

void IBufferILAModel::DefineBypassInstruction() {
    // BYPASS instruction: Direct pass-through when buffer empty
    auto bypass_instr = ila_model_->NewInstr("BYPASS");
    
    // Decode condition: buffer empty, decode ready, input valid, no flush
    auto input_has_valid = (input_valid_ != BvConst(0, PREDICT_WIDTH));
    auto input_has_enabled = (input_enable_ != BvConst(0, PREDICT_WIDTH));
    auto can_bypass = And(And(buffer_empty_, decode_ready_), 
                         And(And(input_has_valid, input_has_enabled), !flush_signal_));
    bypass_instr.SetDecode(can_bypass);
    
    // Direct pass-through of first valid instruction
    auto valid_and_enabled = input_valid_ & input_enable_;
    auto first_valid_idx = PriorityEncoder(valid_and_enabled);
    auto bypass_inst = Load(input_instructions_, first_valid_idx);
    auto bypass_pc = Load(input_pcs_, first_valid_idx);
    
    bypass_instr.SetUpdate(output_instructions_, Store(output_instructions_, BvConst(0, log2_ceil(DECODE_WIDTH)), bypass_inst));
    bypass_instr.SetUpdate(output_pcs_, Store(output_pcs_, BvConst(0, log2_ceil(DECODE_WIDTH)), bypass_pc));
    bypass_instr.SetUpdate(output_valid_, BvConst(1, DECODE_WIDTH));
    
    // Buffer state remains unchanged (still empty), but mark bypass mode
    bypass_instr.SetUpdate(bypass_mode_, BoolConst(true));
    
    LOG_DEBUG("Defined BYPASS instruction");
}

void IBufferILAModel::DefineFlushInstruction() {
    // FLUSH instruction: Clear all buffer state
    auto flush_instr = ila_model_->NewInstr("FLUSH");
    
    // Decode condition: flush signal active
    flush_instr.SetDecode(flush_signal_);
    
    // Reset all pointers and counters
    flush_instr.SetUpdate(head_ptr_, BvConst(0, log2_ceil(IBUF_SIZE)));
    flush_instr.SetUpdate(tail_ptr_, BvConst(0, log2_ceil(IBUF_SIZE)));
    flush_instr.SetUpdate(num_valid_, BvConst(0, log2_ceil(IBUF_SIZE + 1)));
    
    // Reset flags
    flush_instr.SetUpdate(buffer_empty_, BoolConst(true));
    flush_instr.SetUpdate(buffer_full_, BoolConst(false));
    flush_instr.SetUpdate(allow_enq_, BoolConst(true));
    flush_instr.SetUpdate(bypass_mode_, BoolConst(false));
    
    // Clear outputs
    flush_instr.SetUpdate(output_valid_, BvConst(0, DECODE_WIDTH));
    
    LOG_DEBUG("Defined FLUSH instruction");
}

IBufferILAModel::ModelStats IBufferILAModel::GetModelStats() const {
    ModelStats stats;
    stats.num_states = ila_model_->state_num();
    stats.num_inputs = ila_model_->input_num();
    stats.num_instructions = ila_model_->instr_num();
    
    // Calculate total bits (simplified)
    stats.state_bits = log2_ceil(IBUF_SIZE) * 2 + log2_ceil(IBUF_SIZE + 1) + 4 + DECODE_WIDTH;
    stats.input_bits = PREDICT_WIDTH * 2 + 2;
    
    return stats;
}

bool IBufferILAModel::ValidateModel() const {
    // Basic validation checks
    if (!ila_model_) {
        LOG_ERROR("ILA model is null");
        return false;
    }
    
    if (ila_model_->state_num() == 0) {
        LOG_ERROR("No state variables defined");
        return false;
    }
    
    if (ila_model_->instr_num() == 0) {
        LOG_ERROR("No instructions defined");
        return false;
    }
    
    LOG_INFO("Model validation passed");
    return true;
}

bool IBufferILAModel::ExportModel(const std::string& format, const std::string& filename) const {
    try {
        // Note: In real implementation, would use ILAng's export functions
        LOG_INFO("Export to " + format + " format not yet implemented");
        return false;
    } catch (const std::exception& e) {
        LOG_ERROR("Export failed: " + std::string(e.what()));
        return false;
    }
}

// Factory functions
std::shared_ptr<Ila> CreateIBufferILA(const std::string& model_name) {
    auto model = std::make_unique<IBufferILAModel>(model_name);
    return model->GetModel();
}

std::shared_ptr<Ila> CreateSimpleIBufferILA(const std::string& model_name) {
    // Create a simplified version for faster verification
    auto model = std::make_unique<IBufferILAModel>(model_name + "_Simple");
    // Could add simplifications here
    return model->GetModel();
}

} // namespace xiangshan_ila
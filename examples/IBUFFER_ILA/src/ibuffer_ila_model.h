/***************************************************************************************
* IBuffer ILA Model for XiangShan Processor
* 
* This file defines the Instruction-Level Abstraction (ILA) model for the IBuffer
* module from XiangShan processor, enabling formal verification using bounded
* model checking (BMC).
*
* Author: Generated for IMDb-Archive project
* Date: 2025-09-25
***************************************************************************************/

#ifndef IBUFFER_ILA_MODEL_H
#define IBUFFER_ILA_MODEL_H

#include "ilang/ilang++.h"
#include "xiangshan_common.h"
#include <memory>
#include <string>

namespace xiangshan_ila {

/**
 * @class IBufferILAModel
 * @brief ILA model for XiangShan IBuffer module
 * 
 * This class provides an instruction-level abstraction of the IBuffer,
 * focusing on the logical behavior rather than implementation details.
 */
class IBufferILAModel {
public:
    /**
     * @brief Constructor
     * @param model_name Name of the ILA model
     */
    explicit IBufferILAModel(const std::string& model_name = "IBufILA");

    /**
     * @brief Get the ILA model
     * @return Shared pointer to the ILA model
     */
    std::shared_ptr<ilang::Ila> GetModel() const { return ila_model_; }

    /**
     * @brief Get model name
     * @return Model name string
     */
    const std::string& GetModelName() const { return model_name_; }

    /**
     * @brief Get model statistics
     * @return Statistics about the model (states, inputs, instructions)
     */
    struct ModelStats {
        int num_states;        // 状态变量数量
        int num_inputs;        // 输入变量数量
        int num_instructions;  // 指令数量
        int state_bits;        // 状态变量总位数
        int input_bits;        // 输入变量总位数
    };
    
    ModelStats GetModelStats() const;

    /**
     * @brief Validate model consistency
     * @return true if model is consistent, false otherwise
     */
    bool ValidateModel() const;

    /**
     * @brief Export model to various formats
     * @param format Export format ("smt2", "horn", "verilog")
     * @param filename Output filename
     * @return true if export successful
     */
    bool ExportModel(const std::string& format, const std::string& filename) const;

private:
    void DefineStateVariables();    // 定义状态变量
    void DefineInputs();           // 定义输入变量
    void DefineInstructions();     // 定义指令集
    void DefineEnqueueInstruction();  // 定义入队指令
    void DefineDequeueInstruction();  // 定义出队指令
    void DefineBypassInstruction();   // 定义旁路指令
    void DefineFlushInstruction();    // 定义清空指令
    void DefineHelperFunctions();     // 定义辅助函数
    void DefineInitialState();        // 定义初始状态

    std::shared_ptr<ilang::Ila> ila_model_;  // ILAng框架的ILA模型实例
    std::string model_name_;                 // 模型名称

    // State variables - ILA模型的状态空间
    ilang::ExprRef buffer_content_;      // 缓冲区存储（内存模型）
    ilang::ExprRef head_ptr_;            // 头指针（出队位置）
    ilang::ExprRef tail_ptr_;            // 尾指针（入队位置）
    ilang::ExprRef num_valid_;           // 有效条目数量
    ilang::ExprRef allow_enq_;           // 允许入队标志
    ilang::ExprRef buffer_full_;         // 缓冲区满标志
    ilang::ExprRef buffer_empty_;        // 缓冲区空标志
    ilang::ExprRef output_valid_;        // 输出有效信号
    ilang::ExprRef bypass_mode_;         // 旁路模式标志

    // Input variables - ILA模型的输入空间
    ilang::ExprRef input_valid_;         // 输入有效信号
    ilang::ExprRef input_instructions_;  // 输入指令
    ilang::ExprRef input_pcs_;          // 输入PC
    ilang::ExprRef decode_ready_;       // 解码就绪信号
    ilang::ExprRef flush_signal_;       // 清空信号
    ilang::ExprRef input_enable_;       // 输入使能信号

    // Output variables - ILA模型的输出空间
    ilang::ExprRef output_instructions_; // 输出指令
    ilang::ExprRef output_pcs_;         // 输出PC
    ilang::ExprRef output_ready_;       // 输出就绪信号
};

/**
 * @brief Create IBuffer ILA model
 * @param model_name Name for the model
 * @return Shared pointer to ILA model
 */
std::shared_ptr<ilang::Ila> CreateIBufferILA(const std::string& model_name = "IBufILA");

/**
 * @brief Create simplified IBuffer ILA model for quick verification
 * @param model_name Name for the model
 * @return Shared pointer to simplified ILA model
 */
std::shared_ptr<ilang::Ila> CreateSimpleIBufferILA(const std::string& model_name = "SimpleBufILA");

} // namespace xiangshan_ila

#endif // IBUFFER_ILA_MODEL_H
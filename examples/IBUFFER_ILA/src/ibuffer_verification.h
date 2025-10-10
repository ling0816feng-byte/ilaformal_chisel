/***************************************************************************************
* IBuffer Verification Framework for BMC
* 
* This file defines the safety and liveness properties for verifying the IBuffer
* ILA model using bounded model checking.
***************************************************************************************/

#ifndef IBUFFER_VERIFICATION_H
#define IBUFFER_VERIFICATION_H

#include "ilang/ilang++.h"
#include "ibuffer_ila_model.h"
#include "xiangshan_common.h"
#include <vector>
#include <string>
#include <memory>

namespace xiangshan_ila {

/**
 * @class IBufferProperties
 * @brief Defines verification properties for IBuffer ILA model
 */
class IBufferProperties {
public:
    explicit IBufferProperties(std::shared_ptr<ilang::Ila> ila_model);
    
    // Safety Properties
    ilang::ExprRef BufferNoOverflow() const;
    ilang::ExprRef BufferNoUnderflow() const; 
    ilang::ExprRef PointerBounds() const;
    ilang::ExprRef QueueConsistency() const;
    ilang::ExprRef OutputValidity() const;
    ilang::ExprRef StateConsistency() const;
    ilang::ExprRef BufferIntegrity() const;
    
    // Functional Properties
    ilang::ExprRef FIFOOrder() const;
    ilang::ExprRef BypassCorrectness() const;
    ilang::ExprRef FlushCorrectness() const;
    ilang::ExprRef EnqueueCorrectness() const;
    ilang::ExprRef DequeueCorrectness() const;
    
    // Advanced Properties
    ilang::ExprRef NoDataLoss() const;
    ilang::ExprRef NoDataCorruption() const;
    ilang::ExprRef FlowControl() const;
    
    // Get all safety properties
    std::vector<ilang::ExprRef> GetSafetyProperties() const;
    
    // Get all functional properties  
    std::vector<ilang::ExprRef> GetFunctionalProperties() const;
    
    // Get all advanced properties
    std::vector<ilang::ExprRef> GetAdvancedProperties() const;

    // Get property names for reporting
    std::vector<std::string> GetSafetyPropertyNames() const;
    std::vector<std::string> GetFunctionalPropertyNames() const;
    std::vector<std::string> GetAdvancedPropertyNames() const;

private:
    std::shared_ptr<ilang::Ila> ila_model_;
    
    // Helper function to get state variables
    ilang::ExprRef GetState(const std::string& name) const;
    ilang::ExprRef GetInput(const std::string& name) const;
    
    // Helper properties
    ilang::ExprRef IsValidPointer(const ilang::ExprRef& ptr) const;
    ilang::ExprRef IsBufferEmpty() const;
    ilang::ExprRef IsBufferFull() const;
};

/**
 * @class IBufferBMCVerifier
 * @brief BMC verifier for IBuffer properties
 */
class IBufferBMCVerifier {
public:
    IBufferBMCVerifier(std::shared_ptr<ilang::Ila> ila_model, 
                       const VerificationConfig& config = VerificationConfig{});
    
    /**
     * @brief Verify safety properties using BMC
     * @param bound BMC bound (number of steps)
     * @return Verification summary
     */
    VerificationSummary VerifySafetyProperties(int bound = -1);
    
    /**
     * @brief Verify functional properties using BMC
     * @param bound BMC bound
     * @return Verification summary
     */
    VerificationSummary VerifyFunctionalProperties(int bound = -1);
    
    /**
     * @brief Verify advanced properties using BMC
     * @param bound BMC bound
     * @return Verification summary
     */
    VerificationSummary VerifyAdvancedProperties(int bound = -1);
    
    /**
     * @brief Verify all properties
     * @param bound BMC bound
     * @return Comprehensive verification summary
     */
    VerificationSummary VerifyAllProperties(int bound = -1);
    
    /**
     * @brief Generate random test scenarios  
     * @param num_tests Number of test cases
     * @param bound Steps per test
     * @return Verification summary
     */
    VerificationSummary RunRandomTests(int num_tests = 10, int bound = -1);
    
    /**
     * @brief Run custom verification scenario
     * @param properties Custom properties to verify
     * @param property_names Names of the properties
     * @param bound BMC bound
     * @return Verification summary
     */
    VerificationSummary RunCustomVerification(
        const std::vector<ilang::ExprRef>& properties,
        const std::vector<std::string>& property_names,
        int bound = -1);

    /**
     * @brief Set verification configuration
     * @param config New configuration
     */
    void SetConfig(const VerificationConfig& config) { config_ = config; }
    
    /**
     * @brief Get current configuration
     * @return Current configuration
     */
    const VerificationConfig& GetConfig() const { return config_; }

private:
    std::shared_ptr<ilang::Ila> ila_model_;
    std::unique_ptr<IBufferProperties> properties_;
    VerificationConfig config_;
    
    PropertyResult VerifyProperty(const ilang::ExprRef& property, 
                                 const std::string& property_name,
                                 int bound);
    
    void PrintVerificationHeader(const std::string& test_name);
    void PrintVerificationProgress(const std::string& property_name, int current, int total);
    void SaveCounterexample(const std::string& property_name, int bound);
    
    int GetEffectiveBound(int requested_bound) const;
    std::string GenerateResultsDir() const;
};

/**
 * @class IBufferTestSuite
 * @brief Comprehensive test suite for IBuffer verification
 */
class IBufferTestSuite {
public:
    IBufferTestSuite(std::shared_ptr<ilang::Ila> ila_model);
    
    /**
     * @brief Run basic functionality tests
     * @return Test results
     */
    VerificationSummary RunBasicTests();
    
    /**
     * @brief Run stress tests with various scenarios
     * @return Test results
     */
    VerificationSummary RunStressTests();
    
    /**
     * @brief Run corner case tests
     * @return Test results
     */
    VerificationSummary RunCornerCaseTests();
    
    /**
     * @brief Run regression tests
     * @return Test results
     */
    VerificationSummary RunRegressionTests();
    
    /**
     * @brief Run comprehensive test suite
     * @return Complete test results
     */
    VerificationSummary RunAllTests();

private:
    std::shared_ptr<ilang::Ila> ila_model_;
    std::unique_ptr<IBufferBMCVerifier> verifier_;
    
    // Test scenario generators
    std::vector<ilang::ExprRef> GenerateBasicScenarios();
    std::vector<ilang::ExprRef> GenerateStressScenarios();
    std::vector<ilang::ExprRef> GenerateCornerCaseScenarios();
};

} // namespace xiangshan_ila

#endif // IBUFFER_VERIFICATION_H
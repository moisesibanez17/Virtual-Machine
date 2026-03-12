#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include "NumericAutomaton.hpp"

struct TestCase {
    std::string input;
    bool expected;
};

int main() {
    NumericAutomaton automaton;

    std::vector<TestCase> testCases = {
        // Integers
        {"1", true},
        {"123", true},
        {"0", true},
        
        // Decimals
        {"1.0", true},
        {"123.456", true},
        {"0.001", true},
        
        // Scientific Notation
        {"1E10", true},
        {"1.2E-5", true},
        {"12e+3", true},
        {"1.23E45", true},
        
        // Invalid Cases
        {"", false},
        {"1.", false},
        {".1", false},
        {"1..2", false},
        {"1E", false},
        {"1.2E", false},
        {"1E+-5", false},
        {"abc", false},
        {"12.abc", false},
        {"-123", false}, // Unsigned only in this FSA
        {"1.2.3", false},
        {"E10", false}
    };

    std::cout << std::left << std::setw(15) << "Input" 
              << std::setw(10) << "Expected" 
              << std::setw(10) << "Result" 
              << "Status" << std::endl;
    std::cout << std::string(45, '-') << std::endl;

    int passed = 0;
    for (const auto& tc : testCases) {
        bool result = automaton.validate(tc.input);
        bool status = (result == tc.expected);
        if (status) passed++;

        std::cout << std::left << std::setw(15) << (tc.input.empty() ? "(empty)" : tc.input)
                  << std::setw(10) << (tc.expected ? "Valid" : "Invalid")
                  << std::setw(10) << (result ? "Valid" : "Invalid")
                  << (status ? "PASS" : "FAIL") << std::endl;
    }

    std::cout << std::string(45, '-') << std::endl;
    std::cout << "Tests Passed: " << passed << "/" << testCases.size() << std::endl;

    return (passed == testCases.size()) ? 0 : 1;
}

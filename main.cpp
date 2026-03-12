#include "VirtualMachine.hpp"
#include <iostream>
#include <vector>

int main() {
    // Memory layout:
    // 0-20: Code
    // 50: Data point 1
    // 51: Data point 2
    // 60: Pointer for Indirect Addressing (points to 50)

    VirtualMachine vm(100);

    // Initial data setup
    vm.getMemory().write(50, 42);   // Data at address 50
    vm.getMemory().write(51, 8);    // Data at address 51
    vm.getMemory().write(60, 50);   // Pointer at 60 points to address 50

    // Program:
    // 1. LOAD IMMEDIATE 100    -> AC = 100
    // 2. ADD DIRECT 51         -> AC = 100 + Mem[51] = 108
    // 3. STORE INDIRECT 60     -> Mem[Mem[60]] = Mem[50] = 108
    // 4. SUB DIRECT 50         -> AC = 108 - Mem[50] = 0
    // 5. HALT

    std::vector<int> program = {
        LOAD,  IMMEDIATE, 100,  // PC: 0, 1, 2
        ADD,   DIRECT,    51,   // PC: 3, 4, 5
        STORE, INDIRECT,  60,   // PC: 6, 7, 8
        SUB,   DIRECT,    50,   // PC: 9, 10, 11
        HALT                    // PC: 12
    };

    vm.loadProgram(program);

    std::cout << "Initial Data States:" << std::endl;
    std::cout << "Mem[50] (Data): " << vm.getMemory().read(50) << std::endl;
    std::cout << "Mem[51] (Data): " << vm.getMemory().read(51) << std::endl;
    std::cout << "Mem[60] (Ptr to 50): " << vm.getMemory().read(60) << std::endl;
    std::cout << "---------------------------------------" << std::endl;

    vm.run();

    std::cout << "---------------------------------------" << std::endl;
    std::cout << "Final Results:" << std::endl;
    std::cout << "Mem[50] (Should be 108): " << vm.getMemory().read(50) << std::endl;
    std::cout << "AC (Should be 0): " << vm.getCPU().getAC() << std::endl;

    return 0;
}

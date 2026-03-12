#ifndef VIRTUAL_MACHINE_HPP
#define VIRTUAL_MACHINE_HPP

#include "CPU.hpp"
#include "Memory.hpp"
#include <vector>

class VirtualMachine {
public:
    VirtualMachine(size_t memorySize) : memory(memorySize) {}

    void loadProgram(const std::vector<int>& program) {
        for (size_t i = 0; i < program.size(); ++i) {
            memory.write(static_cast<int>(i), program[i]);
        }
    }

    void run() {
        std::cout << "Starting Virtual Machine Execution..." << std::endl;
        cpu.logState(); // Initial state
        while (!cpu.isHalted()) {
            try {
                cpu.execute(memory);
            } catch (const std::exception& e) {
                std::cerr << "Runtime Error: " << e.what() << std::endl;
                break;
            }
        }
        std::cout << "Virtual Machine Halted." << std::endl;
    }

    // Helper to inspect memory if needed
    Memory& getMemory() { return memory; }
    CPU& getCPU() { return cpu; }

private:
    CPU cpu;
    Memory memory;
};

#endif // VIRTUAL_MACHINE_HPP

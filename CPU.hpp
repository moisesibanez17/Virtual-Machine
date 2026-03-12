#ifndef CPU_HPP
#define CPU_HPP

#include <iostream>
#include <iomanip>
#include "Memory.hpp"

enum Opcode {
    HALT = 0,
    LOAD = 1,
    STORE = 2,
    ADD = 3,
    SUB = 4
};

enum AddressingMode {
    IMMEDIATE = 0,
    DIRECT = 1,
    INDIRECT = 2
};

class CPU {
public:
    CPU() : pc(0), ac(0), ir(0) {}

    void setPC(int val) { pc = val; }
    int getPC() const { return pc; }
    int getAC() const { return ac; }
    bool isHalted() const { return halted; }

    void execute(Memory& memory) {
        // Fetch
        ir = memory.read(pc++);
        int opcode = ir;
        
        if (opcode == HALT) {
            halted = true;
            logState();
            return;
        }

        int mode = memory.read(pc++);
        int operand = memory.read(pc++);

        // Decode & Execute
        int value = fetchOperandValue(memory, mode, operand);

        switch (opcode) {
            case LOAD:
                ac = value;
                break;
            case STORE:
                // Special case for store: address depends on mode
                storeValue(memory, mode, operand, ac);
                break;
            case ADD:
                ac += value;
                break;
            case SUB:
                ac -= value;
                break;
            default:
                std::cerr << "Unknown Opcode: " << opcode << std::endl;
                halted = true;
                break;
        }

        logState();
    }

    void logState() const {
        std::cout << "[CPU State] PC: " << std::setw(3) << pc 
                  << " | AC: " << std::setw(5) << ac 
                  << " | IR: " << std::setw(2) << ir << std::endl;
    }

private:
    int pc; // Program Counter
    int ac; // Accumulator
    int ir; // Instruction Register
    bool halted = false;

    int fetchOperandValue(const Memory& memory, int mode, int operand) {
        switch (mode) {
            case IMMEDIATE:
                return operand;
            case DIRECT:
                return memory.read(operand);
            case INDIRECT:
                return memory.read(memory.read(operand));
            default:
                throw std::runtime_error("Invalid Addressing Mode: " + std::to_string(mode));
        }
    }

    void storeValue(Memory& memory, int mode, int operand, int value) {
        int targetAddress = 0;
        switch (mode) {
            case IMMEDIATE:
                throw std::runtime_error("Cannot store to IMMEDIATE value");
            case DIRECT:
                targetAddress = operand;
                break;
            case INDIRECT:
                targetAddress = memory.read(operand);
                break;
            default:
                throw std::runtime_error("Invalid Store Addressing Mode: " + std::to_string(mode));
        }
        memory.write(targetAddress, value);
    }
};

#endif // CPU_HPP

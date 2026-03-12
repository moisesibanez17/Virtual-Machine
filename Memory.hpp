#ifndef MEMORY_HPP
#define MEMORY_HPP

#include <vector>
#include <iostream>
#include <stdexcept>

class Memory {
public:
    Memory(size_t size) : buffer(size, 0) {}

    int read(int address) const {
        validateAddress(address);
        return buffer[address];
    }

    void write(int address, int value) {
        validateAddress(address);
        buffer[address] = value;
    }

    size_t getSize() const { return buffer.size(); }

private:
    std::vector<int> buffer;

    void validateAddress(int address) const {
        if (address < 0 || static_cast<size_t>(address) >= buffer.size()) {
            throw std::out_of_range("Segmentation Fault: Memory access out of bounds at address " + std::to_string(address));
        }
    }
};

#endif // MEMORY_HPP

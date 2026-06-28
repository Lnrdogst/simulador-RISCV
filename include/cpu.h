#ifndef CPU_H
#define CPU_H

#include <cstdint>
#include <vector>

class CPU {
public:
    uint32_t pc;
    uint32_t regs[32];
    std::vector<uint8_t> memory;

    CPU(uint32_t mem_size);

    uint8_t read_byte(uint32_t addr);
    uint16_t read_half(uint32_t addr);
    uint32_t read_word(uint32_t addr);

    void write_byte(uint32_t addr, uint8_t val);
    void write_half(uint32_t addr, uint16_t val);
    void write_word(uint32_t addr, uint32_t val);

    void execute_instruction();
};

#endif

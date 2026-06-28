#include "cpu.h"
#include <iostream>
#include <iomanip>

CPU::CPU(uint32_t mem_size) {
    pc = 0;
    for (int i = 0; i < 32; i++) {
        regs[i] = 0;
    }
    memory.resize(mem_size, 0);
}

uint8_t CPU::read_byte(uint32_t addr) {
    if (addr < memory.size()) {
        return memory[addr];
    }
    return 0;
}

uint16_t CPU::read_half(uint32_t addr) {
    return (uint16_t)read_byte(addr) |
           ((uint16_t)read_byte(addr + 1) << 8);
}

uint32_t CPU::read_word(uint32_t addr) {
    return (uint32_t)read_byte(addr) |
           ((uint32_t)read_byte(addr + 1) << 8) |
           ((uint32_t)read_byte(addr + 2) << 16) |
           ((uint32_t)read_byte(addr + 3) << 24);
}

void CPU::write_byte(uint32_t addr, uint8_t val) {
    if (addr < memory.size()) {
        memory[addr] = val;
    }
}

void CPU::write_half(uint32_t addr, uint16_t val) {
    write_byte(addr, val & 0xFF);
    write_byte(addr + 1, (val >> 8) & 0xFF);
}

void CPU::write_word(uint32_t addr, uint32_t val) {
    write_byte(addr, val & 0xFF);
    write_byte(addr + 1, (val >> 8) & 0xFF);
    write_byte(addr + 2, (val >> 16) & 0xFF);
    write_byte(addr + 3, (val >> 24) & 0xFF);
}

void CPU::execute_instruction() {
    uint32_t instr = read_word(pc);

    uint32_t opcode = instr & 0x7F;
    uint32_t rd     = (instr >> 7) & 0x1F;
    uint32_t funct3 = (instr >> 12) & 0x7;
    uint32_t rs1    = (instr >> 15) & 0x1F;
    uint32_t rs2    = (instr >> 20) & 0x1F;
    uint32_t funct7 = (instr >> 25) & 0x7F;

    int32_t imm_i = (int32_t)instr >> 20;

    int32_t imm_s = ((int32_t)(instr & 0xFE000000) >> 20) |
                    ((instr >> 7) & 0x1F);

    int32_t imm_b = ((int32_t)(instr & 0x80000000) >> 19) |
                    ((instr & 0x80) << 4) |
                    ((instr >> 20) & 0x7E0) |
                    ((instr >> 7) & 0x1E);

    int32_t imm_u = instr & 0xFFFFF000;

    int32_t imm_j = ((int32_t)(instr & 0x80000000) >> 11) |
                    (instr & 0xFF000) |
                    ((instr >> 9) & 0x800) |
                    ((instr >> 20) & 0x7FE);

    switch (opcode) {

        case 0x33: {
            uint32_t val1 = regs[rs1];
            uint32_t val2 = regs[rs2];
            uint32_t result = 0;

            switch (funct3) {
                case 0x0:
                    if (funct7 == 0x20)
                        result = val1 - val2;
                    else
                        result = val1 + val2;
                    break;
                case 0x1:
                    result = val1 << (val2 & 0x1F);
                    break;
                case 0x2:
                    result = ((int32_t)val1 < (int32_t)val2) ? 1 : 0;
                    break;
                case 0x3:
                    result = (val1 < val2) ? 1 : 0;
                    break;
                case 0x4:
                    result = val1 ^ val2;
                    break;
                case 0x5:
                    if (funct7 == 0x20)
                        result = (uint32_t)((int32_t)val1 >> (val2 & 0x1F));
                    else
                        result = val1 >> (val2 & 0x1F);
                    break;
                case 0x6:
                    result = val1 | val2;
                    break;
                case 0x7:
                    result = val1 & val2;
                    break;
            }

            if (rd != 0) regs[rd] = result;
            pc += 4;
            break;
        }

        case 0x13: {
            uint32_t val1 = regs[rs1];
            uint32_t shamt = rs2;
            uint32_t result = 0;

            switch (funct3) {
                case 0x0:
                    result = val1 + (uint32_t)imm_i;
                    break;
                case 0x1:
                    result = val1 << shamt;
                    break;
                case 0x2:
                    result = ((int32_t)val1 < imm_i) ? 1 : 0;
                    break;
                case 0x3:
                    result = (val1 < (uint32_t)imm_i) ? 1 : 0;
                    break;
                case 0x4:
                    result = val1 ^ (uint32_t)imm_i;
                    break;
                case 0x5:
                    if (funct7 == 0x20)
                        result = (uint32_t)((int32_t)val1 >> shamt);
                    else
                        result = val1 >> shamt;
                    break;
                case 0x6:
                    result = val1 | (uint32_t)imm_i;
                    break;
                case 0x7:
                    result = val1 & (uint32_t)imm_i;
                    break;
            }

            if (rd != 0) regs[rd] = result;
            pc += 4;
            break;
        }

        case 0x03: {
            uint32_t addr = regs[rs1] + (uint32_t)imm_i;
            uint32_t result = 0;

            switch (funct3) {
                case 0x0:
                    result = (uint32_t)(int32_t)(int8_t)read_byte(addr);
                    break;
                case 0x1:
                    result = (uint32_t)(int32_t)(int16_t)read_half(addr);
                    break;
                case 0x2:
                    result = read_word(addr);
                    break;
                case 0x4:
                    result = (uint32_t)read_byte(addr);
                    break;
                case 0x5:
                    result = (uint32_t)read_half(addr);
                    break;
            }

            if (rd != 0) regs[rd] = result;
            pc += 4;
            break;
        }

        case 0x23: {
            uint32_t addr = regs[rs1] + (uint32_t)imm_s;
            uint32_t val = regs[rs2];

            switch (funct3) {
                case 0x0:
                    write_byte(addr, val & 0xFF);
                    break;
                case 0x1:
                    write_half(addr, val & 0xFFFF);
                    break;
                case 0x2:
                    write_word(addr, val);
                    break;
            }

            pc += 4;
            break;
        }

        case 0x63: {
            uint32_t val1 = regs[rs1];
            uint32_t val2 = regs[rs2];
            bool taken = false;

            switch (funct3) {
                case 0x0:
                    taken = (val1 == val2);
                    break;
                case 0x1:
                    taken = (val1 != val2);
                    break;
                case 0x4:
                    taken = ((int32_t)val1 < (int32_t)val2);
                    break;
                case 0x5:
                    taken = ((int32_t)val1 >= (int32_t)val2);
                    break;
                case 0x6:
                    taken = (val1 < val2);
                    break;
                case 0x7:
                    taken = (val1 >= val2);
                    break;
            }

            if (taken)
                pc = pc + (uint32_t)imm_b;
            else
                pc += 4;
            break;
        }

        case 0x37: {
            if (rd != 0) regs[rd] = (uint32_t)imm_u;
            pc += 4;
            break;
        }

        case 0x17: {
            if (rd != 0) regs[rd] = pc + (uint32_t)imm_u;
            pc += 4;
            break;
        }

        case 0x6F: {
            if (rd != 0) regs[rd] = pc + 4;
            pc = pc + (uint32_t)imm_j;
            break;
        }

        case 0x67: {
            uint32_t target = (regs[rs1] + (uint32_t)imm_i) & ~(uint32_t)1;
            if (rd != 0) regs[rd] = pc + 4;
            pc = target;
            break;
        }

        case 0x0F: {
            pc += 4;
            break;
        }

        case 0x73: {
            uint32_t csr_imm = (instr >> 20) & 0xFFF;
            if (csr_imm == 0x000) {
                std::cout << "ECALL en PC=0x" << std::hex
                          << std::setw(8) << std::setfill('0') << pc
                          << std::dec << std::endl;
            } else if (csr_imm == 0x001) {
                std::cout << "EBREAK en PC=0x" << std::hex
                          << std::setw(8) << std::setfill('0') << pc
                          << std::dec << std::endl;
            }
            pc += 4;
            break;
        }

        default: {
            std::cout << "Instruccion no soportada: 0x" << std::hex
                      << std::setw(8) << std::setfill('0') << instr
                      << " en PC=0x" << std::setw(8) << std::setfill('0') << pc
                      << std::dec << std::endl;
            pc += 4;
            break;
        }
    }

    regs[0] = 0;
}

#include "cpu.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Uso: " << argv[0] << " <archivo_binario>" << std::endl;
        return 1;
    }

    std::ifstream file(argv[1], std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        std::cout << "Error: no se pudo abrir el archivo " << argv[1] << std::endl;
        return 1;
    }

    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);

    uint32_t mem_size = 1024 * 1024;
    if ((uint32_t)size > mem_size) {
        mem_size = (uint32_t)size + 4096;
    }

    CPU cpu(mem_size);

    file.read(reinterpret_cast<char*>(cpu.memory.data()), size);
    file.close();

    std::cout << "Simulador RISC-V RV32I" << std::endl;
    std::cout << "Programa cargado: " << size << " bytes" << std::endl;

    std::string line;

    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) break;

        std::istringstream iss(line);
        std::string cmd;
        iss >> cmd;

        if (cmd == "step") {
            cpu.execute_instruction();
            std::cout << "PC = 0x" << std::hex << std::setw(8)
                      << std::setfill('0') << cpu.pc << std::dec << std::endl;

        } else if (cmd == "pc") {
            std::cout << "PC = 0x" << std::hex << std::setw(8)
                      << std::setfill('0') << cpu.pc << std::dec << std::endl;

        } else if (cmd == "regs") {
            for (int i = 0; i < 32; i++) {
                std::cout << "x" << std::dec << std::setw(2) << std::setfill('0') << i
                          << " = 0x" << std::hex << std::setw(8) << std::setfill('0')
                          << cpu.regs[i];
                if (i % 4 == 3)
                    std::cout << std::endl;
                else
                    std::cout << "\t";
            }
            std::cout << std::dec;

        } else if (cmd == "mem") {
            uint32_t start = 0, end = 0;
            iss >> std::hex >> start >> end;

            if (end < start) {
                std::cout << "Rango invalido" << std::endl;
                continue;
            }

            for (uint32_t addr = start; addr <= end; addr++) {
                if ((addr - start) % 16 == 0) {
                    if (addr != start) std::cout << std::endl;
                    std::cout << "0x" << std::hex << std::setw(8)
                              << std::setfill('0') << addr << ":  ";
                }
                std::cout << std::hex << std::setw(2) << std::setfill('0')
                          << (unsigned int)cpu.read_byte(addr) << " ";

                if (addr == 0xFFFFFFFF) break;
            }
            std::cout << std::dec << std::endl;

        } else if (cmd == "exit") {
            break;

        } else if (!cmd.empty()) {
            std::cout << "Comando no reconocido: " << cmd << std::endl;
        }
    }

    return 0;
}

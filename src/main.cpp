#include <iostream>
#include <iomanip>
#include <string>
#include <cstdint>
#include <sstream>

std::string decode_thumb(uint16_t opcode) {
    std::ostringstream ss;

    uint8_t op_high = (opcode >> 11) & 0x1F;
    uint8_t reg_d   = (opcode >> 0)  & 0x07;
    uint8_t reg_n   = (opcode >> 3)  & 0x07;
    uint8_t reg_m   = (opcode >> 6)  & 0x07;
    uint8_t imm3    = (opcode >> 6)  & 0x07;
    uint8_t imm8    = opcode & 0xFF;

    if (op_high == 0x04) {
        ss << "MOV R" << +reg_d << ", #" << +imm8;
    }
    else if (op_high == 0x05) {
        ss << "CMP R" << +reg_n << ", #" << +imm8;
    }
    else if (op_high == 0x06) {
        ss << "ADD R" << +reg_d << ", R" << +reg_n << ", #" << +imm3;
    }
    else if (op_high == 0x07) {
        ss << "SUB R" << +reg_d << ", R" << +reg_n << ", #" << +imm3;
    }
    else if (op_high == 0x03) {
        bool is_sub = (opcode >> 9) & 1;
        ss << (is_sub ? "SUB" : "ADD") << " R" << +reg_d << ", R" << +reg_n << ", R" << +reg_m;
    }
    else if (op_high == 0x08) {
        uint8_t op = (opcode >> 6) & 0x0F;
        if      (op == 0x0) ss << "AND R" << +reg_d << ", R" << +reg_m;
        else if (op == 0x2) ss << "EOR R" << +reg_d << ", R" << +reg_m;
        else if (op == 0xC) ss << "ORR R" << +reg_d << ", R" << +reg_m;
        else if (op == 0xE) ss << "BIC R" << +reg_d << ", R" << +reg_m;
        else                ss << "DataProc op=" << +op;
    }
    else if (op_high == 0x09) {
        ss << "LDR R" << +reg_d << ", [PC, #" << (imm8 * 4) << "]";
    }
    else if (op_high == 0x0A) {
        bool is_load = (opcode >> 11) & 0x01;
        ss << (is_load ? "LDR" : "STR") << " R" << +reg_d << ", [R" << +reg_n << ", R" << +reg_m << "]";
    }
    else if ((opcode & 0xFE00) == 0xB400) {
        ss << "PUSH {";
        uint16_t regs = opcode & 0x00FF;
        if (opcode & 0x0100) ss << "LR, ";
        bool first = true;
        for (int i = 0; i < 8; ++i) {
            if (regs & (1 << i)) {
                if (!first) ss << ", ";
                ss << "R" << i;
                first = false;
            }
        }
        ss << "}";
    }
    else if ((opcode & 0xFE00) == 0xBC00) {
        ss << "POP {";
        uint16_t regs = opcode & 0x00FF;
        bool first = true;
        for (int i = 0; i < 8; ++i) {
            if (regs & (1 << i)) {
                if (!first) ss << ", ";
                ss << "R" << i;
                first = false;
            }
        }
        if (opcode & 0x0100) ss << (first ? "" : ", ") << "PC";
        ss << "}";
    }
    else if ((opcode >> 12) == 0xD) {  // 1101 xxxx xxxx xxxx → conditional branches
        uint8_t cond = (opcode >> 8) & 0x0F;
        int8_t imm = static_cast<int8_t>(opcode & 0xFF);
        std::string cond_str[] = {"EQ","NE","CS","CC","MI","PL","VS","VC","HI","LS","GE","LT","GT","LE","AL","?"};
        ss << "B" << cond_str[cond] << " #" << (imm * 2);
    }
    else if ((opcode >> 11) == 0x1C) {  // 11100 xxx xxxx xxxx → unconditional B
        int16_t imm = static_cast<int16_t>((opcode & 0x07FF) << 1);
        if (imm & 0x0800) imm |= 0xF000; // sign extend
        ss << "B #" << imm;
    }
    else {
        ss << "Unknown 0x" << std::hex << std::setw(4) << std::setfill('0') << opcode;
    }

    return ss.str();
}

int main() {
    std::cout << "ARM Thumb Instruction Decoder\n";
    std::cout << "Enter hex opcodes (16-bit), one per line. Type 'done' to quit.\n\n";

    std::string input;
    while (std::getline(std::cin, input)) {
        if (input == "done") break;
        if (input.empty()) continue;

        uint32_t val;
        std::istringstream iss(input);
        if (iss >> std::hex >> val) {
            uint16_t opcode = static_cast<uint16_t>(val & 0xFFFF);
            std::cout << "0x" << std::hex << std::setw(4) << std::setfill('0') << opcode
                      << " → " << decode_thumb(opcode) << "\n";
        } else {
            std::cout << "Invalid hex\n";
        }
    }

    std::cout << "Finished.\n";
    return 0;
}
#include <cstdint>
#include <vector>
#include "sCPU.h"

// Instruction format (8-bit):
// Bits 7-6: opcode (2 bits)
// LOAD (10): 10 DD MMMM (dest=2bits, immediate=4bits)
// ADD  (00): 00 DD S1 S2 (dest=2bits, src1=2bits, src2=2bit)
// JUMP (11): 11 AAAA S2 (address=4bits, src2=2bit)

// Implementation
sCPU::sCPU() : pc_(0) {
    for (int i = 0; i < 8; ++i) {
        regs_[i] = 0;
    }
}

void sCPU::LoadInstructions(const std::vector<uint8_t>& bytes) {
    imem_ = bytes;
}

void sCPU::SetPC(uint32_t pc) {
    pc_ = pc;
}

uint8_t sCPU::FetchInstruction(uint32_t addr) {
    // Fetch 8-bit instruction from byte address
    if (addr >= imem_.size()) {
        return 0;
    }
    return imem_[addr];
}

bool sCPU::ExecuteInstruction(uint8_t& written_reg, uint32_t& written_value) {
    uint8_t instr = FetchInstruction(pc_);
    uint8_t opcode = (instr >> 6) & 0x3;

    bool reg_written = false;

    if (opcode == 2) {
        // LOAD: 10 DD MMMM
        uint8_t dest_reg = (instr >> 4) & 0x3;
        uint32_t immediate = instr & 0xF;

        regs_[dest_reg] = immediate;
        written_reg = dest_reg;
        written_value = immediate;
        reg_written = true;

        pc_++;

    } else if (opcode == 0) {
        // ADD: 00 DD S1 S2
        uint8_t dest_reg = (instr >> 4) & 0x3;
        uint8_t src1_reg = (instr >> 2) & 0x3;
        uint8_t src2_reg = instr & 0x3;

        uint32_t result = regs_[src1_reg] + regs_[src2_reg];
        regs_[dest_reg] = result;
        written_reg = dest_reg;
        written_value = result;
        reg_written = true;

        pc_++;

    } else if (opcode == 3) {
        // JUMP: 11 AAAA S2
        uint8_t target_addr = (instr >> 2) & 0xF;
        pc_ = target_addr;

    } else {
        pc_++;
    }

    return reg_written;
}

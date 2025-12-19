#include <cstdint>
#include <vector>

class sCPU {
    public:
        sCPU();

        // Load program as raw instruction bytes (little-endian 16-bit words)
        void LoadInstructions(const std::vector<uint8_t>& bytes);

        // Set program counter (instruction index)
        void SetPC(uint32_t pc);

        // Execute one instruction at PC
        // Returns true if a register was written
        bool ExecuteInstruction(uint8_t& written_reg, uint32_t& written_value);

    private:
        // Architectural state
        uint32_t pc_;
        uint32_t regs_[8];

        // Instruction memory (raw bytes)
        std::vector<uint8_t> imem_;
};

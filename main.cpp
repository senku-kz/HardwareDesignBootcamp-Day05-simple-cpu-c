// Simple driver for sCPU
#include <cstdint>
#include <iostream>
#include <vector>

#include "sCPU.h"

int main() {
	sCPU cpu;

    // show initial state of registers
    std::cout << std::string(50, '#') << "\n";
    std::cout << "Initial register state:\n";
    std::cout << "\t pc = " << static_cast<int>(cpu.getPc()) << "\n";

    for (int i = 0; i < 8; ++i) {
        std::cout << "\t R" << i << " = " << static_cast<int>(cpu.getRegister(i)) << "\n";
    }

    std::cout << std::string(50, '#') << "\n\n";



    std::cout << "Loading and fetching program instructions:\n";

	// Program instructions in binary:
    // 10001010    # 0: li r0, 10
    // 10010000    # 1: li r1, 0
    // 10100000    # 2: li r2, 0
    // 10110001    # 3: li r3, 1
    // 00010111    # 4: add r1, r1, r3
    // 00101001    # 5: add r2, r2, r1
    // 11010001    # 6: bner0 r1, 4
    // 11011111    # 7: bner0 r3, 7

	std::vector<uint8_t> program = {
		0b10001010,
		0b10010000,
		0b10100000,
		0b10110001,
		0b00010111,
		0b00101001,
		0b11010001,
		0b11011111
	};

    for (int i = 0; i < program.size(); ++i) {
        std::cout << "\t Loaded  Instruction " << i << ": "
                  << std::bitset<8>(program[i]) << "\n";
    }

	cpu.loadInstructions(program);

    // for (int i = 0; i < program.size(); ++i) {
    //     std::cout << "\t Fetched Instruction " << i << ": "
    //               << std::bitset<8>(cpu.fetchInstruction(i)) << "\n";
    // }

    std::cout << std::string(50, '#') << "\n\n";


	cpu.setPc(0);

	uint8_t written_reg = 0;
	uint8_t written_val = 0;

	// Execute limited number of steps to avoid infinite loop
	for (int step = 0; step < 100; ++step) {

		bool reg_written = cpu.executeInstruction(written_reg, written_val);

		if (reg_written) {
			std::cout << "step " << step
					  << ": r" << static_cast<int>(written_reg)
					  << " = " << static_cast<int>(written_val) << ";\n";
		}
		
		// Break if we're looping at instruction 7
		if (cpu.getPc() == 7 && step > 50) {
			std::cout << "Breaking out of infinite loop at instruction 7\n";
			break;
		}
	}

	std::cout << "\n" << std::string(50, '#') << "\n";
	std::cout << "Final register state:\n";
	std::cout << "\t pc = " << static_cast<int>(cpu.getPc()) << "\n";
	for (int i = 0; i < 4; ++i) {
		std::cout << "\t R" << i << " = " << static_cast<int>(cpu.getRegister(i)) << "\n";
	}
	std::cout << std::string(50, '#') << "\n";

	std::cout << "Done.\n";
	return 0;
}

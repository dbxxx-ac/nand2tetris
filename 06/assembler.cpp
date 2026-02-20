#include "code.h"
#include "parser.h"
#include "symbol_table.h"

#include <bitset>
#include <fstream>
#include <iostream>
#include <string>

int main(int argc, char** argv) {
	if (argc != 2) {
		std::cerr << "Usage: " << argv[0] << " <input_file.asm>" << std::endl;
		return 1;
	}
	std::string inputFile = argv[1];
	std::string outputFile = inputFile.substr(0, inputFile.find_last_of('.')) + ".hack";
	Parser parser(inputFile);
	SymbolTable symbolTable;
	std::ofstream output(outputFile);
	if (!output.is_open()) {
		std::cerr << "Could not open output file: " << outputFile << std::endl;
		return 1;
	}

	int count = -1;
	// First pass: handle labels
	while (parser.advance()) {
		if (parser.instructionType() == InstructionType::L_Instruction) {
			symbolTable.addEntry(parser.symbol(), count + 1);
		} else {
			count++;
		}
	}

	// Second pass: generate code
	parser.reset();
	bool firstInstruction = true;
	int ram_address = 16;
	while (parser.advance()) {
		if (parser.instructionType() == InstructionType::L_Instruction) {
			continue;
		}
		if (!firstInstruction) {
			output << std::endl;
		} else {
			firstInstruction = false;
		}
		
		if (parser.instructionType() == InstructionType::A_Instruction) {
			std::string symbol = parser.symbol();
			int address;
			if (std::isdigit(symbol[0])) {
				address = std::stoi(symbol);
			} else {
				if (!symbolTable.contains(symbol)) {
					symbolTable.addEntry(symbol, ram_address++);
				}
				address = symbolTable.getAddress(symbol);
			}
			output << "0" << std::bitset<15>(address);
		} else {
			std::string compBits = comp(parser.comp());
			std::string destBits = dest(parser.dest());
			std::string jumpBits = jump(parser.jump());
			output << "111" << compBits << destBits << jumpBits;
		}
	}

	output.flush();
	output.close();
	std::cout << "Assembly completed. Output written to: " << outputFile << std::endl;
	return 0;
}
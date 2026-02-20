#pragma once

#include <fstream>
#include <string>

enum InstructionType {
	A_Instruction,
	C_Instruction,
	L_Instruction
};

class Parser {
public:
	Parser(const std::string& filename);
	~Parser();

	bool advance();
	InstructionType instructionType() const;
	std::string symbol() const;
	std::string dest() const;
	std::string comp() const;
	std::string jump() const;
	void reset();

private:
	bool _hasMoreLines();
	std::ifstream file_;
	std::string currentLine_;
	InstructionType type_;
};

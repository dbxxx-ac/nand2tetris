#include "parser.h"

#include <bits/stl_algo.h>
#include <cctype>
#include <stdexcept>
#include <string>

Parser::Parser(const std::string& filename) : file_(filename) {
	if (!file_.is_open()) {
		throw std::runtime_error("Could not open file: " + filename);
	}
}

Parser::~Parser() {
	if (file_.is_open()) {
		file_.close();
	}
}

bool Parser::_hasMoreLines() {
	return file_.peek() != EOF;
}

bool Parser::advance() {
	do {
		if (!_hasMoreLines()) return false;
		std::getline(file_, currentLine_);

		// Remove comments and whitespace
		size_t commentPos = currentLine_.find("//");
		if (commentPos != std::string::npos) {
			currentLine_ = currentLine_.substr(0, commentPos);
		}
		currentLine_.erase(std::remove_if(currentLine_.begin(), currentLine_.end(), isspace), currentLine_.end());

		if (currentLine_.empty()) {
			type_ = L_Instruction; // Default to L_Instruction for empty lines
		} else if (currentLine_[0] == '@') {
			type_ = A_Instruction;
		} else if (currentLine_[0] == '(' && currentLine_.back() == ')') {
			type_ = L_Instruction;
		} else {
			type_ = C_Instruction;
		}
	} while (currentLine_.empty());
	return true;
}

InstructionType Parser::instructionType() const {
	return type_;
}

std::string Parser::symbol() const {
	if (type_ == A_Instruction) {
		return currentLine_.substr(1); // Remove '@'
	} else if (type_ == L_Instruction) {
		return currentLine_.substr(1, currentLine_.size() - 2); // Remove '(' and ')'
	}
	return "";
}

std::string Parser::dest() const {
	if (type_ == C_Instruction) {
		size_t eqPos = currentLine_.find('=');
		if (eqPos != std::string::npos) {
			return currentLine_.substr(0, eqPos);
		}
	}
	return "";
}

std::string Parser::comp() const {
	if (type_ == C_Instruction) {
		size_t eqPos = currentLine_.find('=');
		size_t semicolonPos = currentLine_.find(';');
		size_t start = (eqPos != std::string::npos) ? eqPos + 1 : 0;
		size_t end = (semicolonPos != std::string::npos) ? semicolonPos : currentLine_.size();
		return currentLine_.substr(start, end - start);
	}
	return "";
}

std::string Parser::jump() const {
	if (type_ == C_Instruction) {
		size_t semicolonPos = currentLine_.find(';');
		if (semicolonPos != std::string::npos) {
			return currentLine_.substr(semicolonPos + 1);
		}
	}
	return "";
}

void Parser::reset() {
	file_.clear();
	file_.seekg(0, std::ios::beg);
	currentLine_.clear();
}

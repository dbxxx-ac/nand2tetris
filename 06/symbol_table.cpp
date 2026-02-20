#include "symbol_table.h"

#include <stdexcept>
#include <string>
#include <unordered_map>

SymbolTable::SymbolTable() {
	// Predefined symbols
	table_["SP"] = 0;
	table_["LCL"] = 1;
	table_["ARG"] = 2;
	table_["THIS"] = 3;
	table_["THAT"] = 4;
	for (int i = 0; i <= 15; ++i) {
		table_["R" + std::to_string(i)] = i;
	}
	table_["SCREEN"] = 16384;
	table_["KBD"] = 24576;
}

void SymbolTable::addEntry(const std::string& symbol, int address) {
	if (!contains(symbol)) {
		table_[symbol] = address;
	}
}

bool SymbolTable::contains(const std::string& symbol) const {
	return table_.find(symbol) != table_.end();
}

int SymbolTable::getAddress(const std::string& symbol) const {
	if (contains(symbol)) {
		return table_.at(symbol);
	}
	throw std::invalid_argument("Symbol not found: " + symbol);
}

#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H
#include <unordered_map>
#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>
#include "../architecture/architecture.h++"

namespace symboltable {


    class SymbolTable {
        private:
        std::unordered_map<std::string, size_t> symbolTable;
        size_t stackIndex = 0;

        public:
        void register_variable(std::string &variable) {
            this->symbolTable[variable] = stackIndex;
            stackIndex += architecture::WORD_SIZE;
            return;
        }

        size_t get_stack_index(std::string &variable) {

            auto it = std::find(this->symbolTable.begin(), this->symbolTable.end(), variable);
            if(it != this->symbolTable.end()) {
                return it->second;
            } else {
                return SIZE_MAX;
            }

            return SIZE_MAX;
        }



    };
};


#endif

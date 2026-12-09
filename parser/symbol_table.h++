#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H
#include <unordered_map>
#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>
#include <tuple>
#include "../architecture/architecture.h++"

namespace symboltable {


    class SymbolTable {
        private:
        std::vector<std::tuple<std::string, size_t>> symbolTable;
        //Stores variables as well as labels
        size_t stackIndex = 0;

        public:
        void register_identifier(std::string &identifier) {
            this->symbolTable.push_back(std::make_tuple(identifier, this->stackIndex));
            stackIndex += architecture::WORD_SIZE;
            return;
        }

        size_t get_address(std::string &identifier) {

            auto it = std::find_if(
                this->symbolTable.begin(),
                this->symbolTable.end(),
                [&identifier](const auto& entry) {
                    return std::get<0>(entry) == identifier;
                }
            );

            if (it != this->symbolTable.end()) {
                return std::get<1>(*it);
            }            

            return SIZE_MAX;
        }

        bool search_for(std::string &identifier) {
            if(get_address(identifier) == SIZE_MAX) {
                return false;
            } else {
                return true;
            }
            return false;
        }

    };
};


#endif

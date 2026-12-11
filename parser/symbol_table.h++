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

    
    std::vector<std::tuple<std::string, size_t>> symbolTable;
    //Stores variables as well as labels
    size_t stackIndex = 0;
    
    class SymbolTable {

        public:
        static void register_identifier(const std::string &identifier) {

            if(symboltable::SymbolTable::search_for(identifier)) {
                return;
            }
            
            symbolTable.push_back(std::make_tuple(identifier, stackIndex));
            stackIndex += architecture::WORD_SIZE;
            return;
        }

        static size_t get_address(const std::string &identifier) {

            auto it = std::find_if(
                symbolTable.begin(),
                symbolTable.end(),
                [&identifier](const auto& entry) {
                    return std::get<0>(entry) == identifier;
                }
            );

            if (it != symbolTable.end()) {
                return std::get<1>(*it);
            }            

            return SIZE_MAX;
        }

        static bool search_for(const std::string &identifier) {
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

#ifndef REGISTER_ALLOCATOR_H
#define REGISTER_ALLOCATOR_H
#include <vector>
#include <cctype>
#include <cstdint>
#include <algorithm>
#include <iostream>
#include <string>
#include <set>
#include "../lexer/tokens.h++"
#include "../architecture/architecture.h++"
#include "../parser/symbol_table.h++"



namespace register_allocator {


    std::vector<std::string> regs(architecture::N_REGISTERS);

    class RegisterAllocator {
        private:



        public:

        static size_t load(const std::string &variable) {

            if(register_allocator::RegisterAllocator::in_register(variable)) {
                return register_allocator::RegisterAllocator::get_register_index(variable);
            }
            size_t regI = 0;

            bool looped = false;
            for(size_t i = 0; i < regs.size(); i++) {
                std::string &str = regs[i];

                if(str == "") {
                    looped = true;
                    str = variable;
                    regI = i;
                }
            }
            
            if(!looped) {
                regs.front() = variable;
                regI = 0;
            }
           
            size_t addr = symboltable::SymbolTable::get_address(variable); 
            std::string instruction = architecture::instruction_generator::mov(regI, addr);

            std::cout << instruction;

            return 0;
        }

        static bool in_register(const std::string &variable) {

            auto it = std::find(regs.begin(), regs.end(), variable);
            if(it != regs.end()) {
                return true;

            } else {
                return false;

            }
            return false;
        }

        static size_t get_register_index(const std::string &variable) {

            auto it = std::find(regs.begin(), regs.end(), variable);
            if(it != regs.end()) {
                return std::distance(regs.begin(), it);

            } else {
                return SIZE_MAX;
            }
            return SIZE_MAX;
        }

        void disp(void) {

            std::cout << "Register states:\n";
            for(size_t i = 0; i < regs.size(); i++) {
                
                std::string &currentStr = regs[i];
                std::cout << "\t R" << i << ": " << currentStr << "\n";
            }

            return;
        }
    };
};



#endif

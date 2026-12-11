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
        static void flush_registers(void) {
            for(size_t i = 0; i < regs.size(); i++) {
                free_register(i);
            }
        }
        static void tie_to_register(const std::string &variable, size_t reg) {

            if(!regs[reg].empty()) {
                size_t addr = symboltable::SymbolTable::get_address(regs[reg]);
                std::string instruction = architecture::instruction_generator::save(addr, reg);
                std::cout << instruction;
            }
           
            if(register_allocator::RegisterAllocator::in_register(variable)) {
                size_t idx = register_allocator::RegisterAllocator::get_register_index(variable);
                regs[idx] = "";
            }                        

            regs[reg] = variable;
            return;
        }

        static void free_register(size_t reg) {

            if(!regs[reg].empty()) {

                size_t addr =
                    symboltable::SymbolTable::get_address(regs[reg]);

                std::cout <<
                    architecture::instruction_generator::save(addr, reg);

                regs[reg].clear();
            }
        }

        static size_t load(const std::string &variable, size_t protectedReg = 0) {

            if(register_allocator::RegisterAllocator::in_register(variable)) {
                return register_allocator::RegisterAllocator::get_register_index(variable);
            }


            size_t regI = 1;

            bool looped = false;
            for(size_t i = 0; i < regs.size(); i++) {

                if(i == protectedReg) {
                    continue;
                }

                std::string &str = regs[i];

                if(str == "") {
                    looped = true;
                    str = variable;
                    regI = i;
                    break;
                }
            }

            size_t overwrite = 1;
            if(protectedReg != SIZE_MAX) {
                if(protectedReg == 0) {
                    overwrite = 1;
                } else {
                    overwrite = 0;
                }
            }

            if(!looped) {
                size_t addr = symboltable::SymbolTable::get_address(regs[overwrite]);
                std::string instruction = architecture::instruction_generator::save(addr, overwrite);
                std::cout << instruction;

                regs[overwrite] = variable;
                regI = overwrite;
            }
            
            size_t addr = symboltable::SymbolTable::get_address(variable); 

            std::string instruction = architecture::instruction_generator::load(regI, addr);

            std::cout << instruction;

            return regI;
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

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


    class RegisterAllocator {
        private:

        std::vector<std::string> regs;


        public:

        RegisterAllocator(void) {

            if(architecture::N_REGISTERS == 2) {
                throw std::invalid_argument("Architecture must have at least two registers available");
            }

            this->regs.resize(architecture::N_REGISTERS);
            std::fill(this->regs.begin(), this->regs.end(), "");
        }

        void load(std::string &variable) {

            for(std::string &str : this->regs) {
                if(str == "") {
                    str = variable;
                    return;
                }
            }

            //Replace with LRU algorithm
            this->regs.front() = variable;

            return;
        }

        bool in_register(std::string &variable) {

            auto it = std::find(this->regs.begin(), this->regs.end(), variable);
            if(it != this->regs.end()) {
                return true;

            } else {
                return false;

            }
            return false;
        }

        size_t get_register_index(std::string &variable) {

            auto it = std::find(this->regs.begin(), this->regs.end(), variable);
            if(it != this->regs.end()) {
                return std::distance(this->regs.begin(), it);

            } else {
                return SIZE_MAX;
            }
            return SIZE_MAX;
        }

        void disp(void) {

            std::cout << "Register states:\n";
            for(size_t i = 0; i < this->regs.size(); i++) {
                
                std::string &currentStr = this->regs[i];
                std::cout << "\t R" << i << ": " << currentStr << "\n";
            }

            return;
        }
    };
};



#endif

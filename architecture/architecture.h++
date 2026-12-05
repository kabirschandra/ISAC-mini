#ifndef ARCHITECTURE_H
#define ARCHITECTURE_H
#include <string>

namespace architecture {

    const int WORD_SIZE = 4; //4 bytes
    const int N_REGISTERS = 6;

    namespace instruction_generator {

        //IMM
        const std::string imm(size_t registerID, int immediate) {
            return "imm R" + std::to_string(registerID) + " R" + std::to_string(immediate);
        }
        //MOV
        const std::string mov(size_t rDest, size_t rSrc) {
            return "mov R" + std::to_string(rDest) + " R" + std::to_string(rSrc);
        }
        //ADD
        const std::string add(size_t rDest, size_t rSrc1, size_t rSrc2) {
            return "add R" + std::to_string(rDest) + " R" + std::to_string(rSrc1) + " R" + std::to_string(rSrc2);
        }
        //SUB
        const std::string sub(size_t rDest, size_t rSrc1, size_t rSrc2) {
            return "sub R" + std::to_string(rDest) + " R" + std::to_string(rSrc1) + " R" + std::to_string(rSrc2);
        }
        //MUL
        const std::string mul(size_t rDest, size_t rSrc1, size_t rSrc2) {
            return "mul R" + std::to_string(rDest) + " R" + std::to_string(rSrc1) + " R" + std::to_string(rSrc2);
        }
        //DIV
        const std::string div(size_t rDest, size_t rSrc1, size_t rSrc2) {
            return "div R" + std::to_string(rDest) + " R" + std::to_string(rSrc1) + " R" + std::to_string(rSrc2);
        }
        //Equal to
        const std::string equal_to(size_t rSrc1, size_t rSrc2, std::string &label) {
            return "eqa R" + std::to_string(rSrc1) + " R" + std::to_string(rSrc2) + " " + label;
        }
        //Greater than
        const std::string greater_than(size_t rSrc1, size_t rSrc2, std::string &label) {
            return "gtr R" + std::to_string(rSrc1) + " R" + std::to_string(rSrc2) + " " + label;
        }
    } 
};



#endif

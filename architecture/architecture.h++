#ifndef ARCHITECTURE_H
#define ARCHITECTURE_H
#include <string>

namespace architecture {

    const int WORD_SIZE = 4; //4 bytes
    const int N_REGISTERS = 6;

    namespace instruction_generator {

        //IMM
        const std::string imm(const size_t registerID, const std::string immediate) {
            return "imm R" + std::to_string(registerID) + " R" + immediate;
        }
        //MOV
        const std::string mov(const size_t rDest, const size_t addr) {
            return "mov R" + std::to_string(rDest) + " R" + std::to_string(addr);
        }
        //ADD
        const std::string add(const size_t rDest, const size_t rSrc1, const size_t rSrc2) {
            return "add R" + std::to_string(rDest) + " R" + std::to_string(rSrc1) + " R" + std::to_string(rSrc2);
        }
        //SUB
        const std::string sub(const size_t rDest, const size_t rSrc1, const size_t rSrc2) {
            return "sub R" + std::to_string(rDest) + " R" + std::to_string(rSrc1) + " R" + std::to_string(rSrc2);
        }
        //MUL
        const std::string mul(const size_t rDest, const size_t rSrc1, const size_t rSrc2) {
            return "mul R" + std::to_string(rDest) + " R" + std::to_string(rSrc1) + " R" + std::to_string(rSrc2);
        }
        //DIV
        const std::string div(const size_t rDest, const size_t rSrc1, const size_t rSrc2) {
            return "div R" + std::to_string(rDest) + " R" + std::to_string(rSrc1) + " R" + std::to_string(rSrc2);
        }
        //Equal to
        const std::string equal_to(const size_t rSrc1, const size_t rSrc2, std::string &label) {
            return "eqa R" + std::to_string(rSrc1) + " R" + std::to_string(rSrc2) + " " + label;
        }
        //Greater than
        const std::string greater_than(const size_t rSrc1, const size_t rSrc2, std::string &label) {
            return "gtr R" + std::to_string(rSrc1) + " R" + std::to_string(rSrc2) + " " + label;
        }
        //Label
        const std::string label(const std::string &labelName) {
            return "label " + labelName;
        }
        //Goto
        const std::string go_to(const std::string &labelName) {
            return "goto " + labelName;
        }

    } 
};



#endif

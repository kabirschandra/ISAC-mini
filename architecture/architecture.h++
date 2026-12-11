#ifndef ARCHITECTURE_H
#define ARCHITECTURE_H
#include <string>

namespace architecture {

    const int WORD_SIZE = 4; //4 bytes
    const int N_REGISTERS = 6;

    namespace instruction_generator {

        //IMM
        const std::string imm(const size_t registerID, const std::string immediate) {
            return "imm R" + std::to_string(registerID) + " C" + immediate + "\n";
        }
        //LOAD
        const std::string load(const size_t rDest, const size_t addr) {
            return "ldr R" + std::to_string(rDest) + " A" + std::to_string(addr) + "\n";
        }
        //SAVE
        const std::string save(const size_t addr, const size_t rSrc) {
            return "sav A" + std::to_string(addr) + " R" + std::to_string(rSrc) + "\n";
        }
        //ADD
        const std::string add(const size_t rDest, const size_t rSrc1, const size_t rSrc2) {
            return "add R" + std::to_string(rDest) + " R" + std::to_string(rSrc1) + " R" + std::to_string(rSrc2) + "\n";
        }
        //SUB
        const std::string sub(const size_t rDest, const size_t rSrc1, const size_t rSrc2) {
            return "sub R" + std::to_string(rDest) + " R" + std::to_string(rSrc1) + " R" + std::to_string(rSrc2) + "\n";
        }
        //MUL
        const std::string mul(const size_t rDest, const size_t rSrc1, const size_t rSrc2) {
            return "mul R" + std::to_string(rDest) + " R" + std::to_string(rSrc1) + " R" + std::to_string(rSrc2) + "\n";
        }
        //DIV
        const std::string div(const size_t rDest, const size_t rSrc1, const size_t rSrc2) {
            return "div R" + std::to_string(rDest) + " R" + std::to_string(rSrc1) + " R" + std::to_string(rSrc2) + "\n";
        }
        //Equal to
        const std::string equal_to(const size_t rSrc1, const size_t rSrc2, std::string &label) {
            return "eqa R" + std::to_string(rSrc1) + " R" + std::to_string(rSrc2) + " " + label + "\n";
        }
        //Greater than
        const std::string greater_than(const size_t rSrc1, const size_t rSrc2, std::string &label) {
            return "gtr R" + std::to_string(rSrc1) + " R" + std::to_string(rSrc2) + " " + label + "\n";
        }
        //Label
        const std::string label(const std::string &labelName) {
            return "label " + labelName + "\n";
        }
        //Goto
        const std::string go_to(const std::string &labelName) {
            return "goto " + labelName + "\n";
        }

    } 
};



#endif

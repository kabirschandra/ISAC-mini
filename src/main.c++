#include <exception>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "../lexer/tokens.h++"
#include "../lexer/tokeniser.h++"
#include "../parser/parser.h++"

int main(int argc, char *argv[]) {

    if(argc != 2) {
        throw std::invalid_argument("Expect filename");
    }

    std::ifstream file(argv[1]);
    if(!file.is_open()) {
        std::cout << "Error reading: " << argv[1] << "\n";
        return 1;
    }


    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string str = buffer.str();

    tokeniser::Tokeniser t(str);
    auto v = t.get_tokens();
    parser::Parser::parse(v);

    return 0;
}


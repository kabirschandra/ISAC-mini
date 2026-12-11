#include "../lexer/tokens.h++"
#include "../lexer/tokeniser.h++"
#include "../parser/parser.h++"

int main(void) {


    std::string str = "DEC x = 10";



    tokeniser::Tokeniser t(str);
    auto v = t.get_tokens();
    parser::Parser::parse(v);

    return 0;
}


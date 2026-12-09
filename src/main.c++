#include "../lexer/tokens.h++"
#include "../lexer/tokeniser.h++"
#include "../parser/parser.h++"

int main(void) {


    std::string str = "10 +  +    +";    
    tokeniser::Tokeniser t(str);
    auto v = t.get_tokens();
    for(auto &i : v) {
        i.disp();
    }

    return 0;
}


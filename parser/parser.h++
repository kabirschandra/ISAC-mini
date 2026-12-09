#ifndef PARSER_H
#define PARSER_H
#include <stack>
#include <iostream>
#include "../lexer/tokeniser.h++"
#include "../lexer/tokens.h++"


namespace parser {

    std::stack<size_t> jumpReturnAddress;
    size_t i = 0;

    class Parser {

        static bool parse_kw_dec(std::vector<token::Token> &tokenStream, std::string &fileNameOut) {

            return true;
        }

        static bool parse_kw_if(std::vector<token::Token> &tokenStream, std::string &fileNameOut) {

            return true;
        }

        static bool parse_kw_label(std::vector<token::Token> &tokenStream, std::string &fileNameOut) {

            return true;
        }

        static bool parse_kw_set(std::vector<token::Token> &tokenStream, std::string &fileNameOut) {

            return true;
        }

        static bool parse(std::vector<token::Token> &tokenStream, std::string &fileNameOut) {

            
            token::Token &current = tokenStream.front();
            size_t i = 0;
            while(current.get_token_identifier() != token::TOKEN_IDENTIFIER::NONE) {

                current = tokenStream[i];
                switch(current.get_token_identifier()) {

                    case token::TOKEN_IDENTIFIER::kwDEC: {

                        if(!parse_kw_dec(tokenStream, fileNameOut)) {
                            return false;
                        }

                        break;
                    } case token::TOKEN_IDENTIFIER::kwIF: {

                        if(!parse_kw_if(tokenStream, fileNameOut)) {
                            return false;
                        }

                        break;
                    } case token::TOKEN_IDENTIFIER::kwLABEL: {

                        if(!parse_kw_label(tokenStream, fileNameOut)) {
                            return false;
                        }

                        break;
                    } case token::TOKEN_IDENTIFIER::kwSET: {

                        if(!parse_kw_set(tokenStream, fileNameOut)) {
                            return false;
                        }

                        break;
                    } default: {

                        std::cout << "Parser expected expression\n";
                        return false;
                        break;
                    }

                }

            }

            return true;
        }

    };
};


#endif

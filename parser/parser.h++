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
            //DEC X = 10 + ...

            return true;
        }

        static bool parse_kw_if(std::vector<token::Token> &tokenStream, std::string &fileNameOut) {
            //IF X == Y ... END


            return true;
        }


        static bool parse_kw_end(std::vector<token::Token> &tokenStream, std::string &fileNameOut) {
            //END

            return true;
        }

        static bool parse_kw_label(std::vector<token::Token> &tokenStream, std::string &fileNameOut) {
            //LABEL X


            return true;
        }

        static bool parse_kw_goto(std::vector<token::Token> &tokenStream, std::string &fileNameOut) {
            //GOTO X = ...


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

                    } case token::TOKEN_IDENTIFIER::kwEND: {

                        if(!parse_kw_end(tokenStream, fileNameOut)) {
                            return false;
                        }

                        break;

                    } case token::TOKEN_IDENTIFIER::kwLABEL: {

                        if(!parse_kw_label(tokenStream, fileNameOut)) {
                            return false;
                        }

                        break;
                    } case token::TOKEN_IDENTIFIER::kwGOTO: {

                        if(!parse_kw_goto(tokenStream, fileNameOut)) {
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

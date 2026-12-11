#ifndef PARSER_H
#define PARSER_H
#include <stack>
#include <iostream>
#include "../lexer/tokeniser.h++"
#include "../lexer/tokens.h++"
#include "./symbol_table.h++"
#include "../optimiser/register_allocator.h++"

namespace parser {

    std::stack<std::string> jumpReturnAddress;
    size_t jReturnIdx = 0;
    size_t i = 0;

    class Parser {
        private:
        static bool expect(const std::vector<token::Token> &tokenStream, const token::TOKEN_IDENTIFIER expected) {

            if(tokenStream[i].get_token_identifier() == expected) {
                return true;
            } else {
                throw std::invalid_argument("Expected: " + token::Token::decode_token_identifier(expected) +  
                " but found " + token::Token::decode_token_identifier(tokenStream[i].get_token_identifier()));
                return false;
            }

            return true;
        }

        static bool expect(const std::vector<token::Token> &tokenStream, const std::vector<token::TOKEN_IDENTIFIER> &expected) {

            auto it = std::find(expected.begin(), expected.end(), tokenStream[i].get_token_identifier());
            if(it != expected.end()) {
                return true;

            } else {
                throw std::invalid_argument("Expected" + token::Token::decode_token_identifier(expected.front()) +  
                " but found " + token::Token::decode_token_identifier(tokenStream[i].get_token_identifier()));
                return false;
            }

            return true;
        }

        static bool parse_kw_dec(std::vector<token::Token> &tokenStream) {
            //DEC X = 10 + ...
            expect(tokenStream, token::TOKEN_IDENTIFIER::IDENTIFIER);
            symboltable::SymbolTable::register_identifier(tokenStream[i].get_token_literal());
            i++;
            expect(tokenStream, token::TOKEN_IDENTIFIER::sEquals);
            i++;

            token::Token &token = tokenStream[i];
            token::TOKEN_IDENTIFIER operation;
            bool expectSymbol = true;
            bool loadArg1 = true;
            size_t arg1R;
            size_t arg2R;
            while(true) {

                if(expectSymbol) {

                    switch(token.get_token_identifier()) {
                        case token::TOKEN_IDENTIFIER::sPlus: {
                        } case token::TOKEN_IDENTIFIER::sMinus: {
                        } case token::TOKEN_IDENTIFIER::sMultiply: {
                        } case token::TOKEN_IDENTIFIER::sDivide: {
                            operation = token.get_token_identifier();
                            break;

                        } default: {
                            //End of stream
                            goto exit;
                        }
                    }

                } else {

                    switch(token.get_token_identifier()) {
                        case token::TOKEN_IDENTIFIER::IDENTIFIER: {
                            
                            if(loadArg1) {
                                arg1R = register_allocator::RegisterAllocator::load(token.get_token_literal());
                                loadArg1 = false;

                            } else {
                                arg2R = register_allocator::RegisterAllocator::load(token.get_token_literal());
                            }

                            break;

                        } case token::TOKEN_IDENTIFIER::litINT: {

                            if(loadArg1) {
                                architecture::instruction_generator::imm(arg1R, token.get_token_literal());
                                loadArg1 = false;

                            } else {
                                architecture::instruction_generator::imm(arg2R, token.get_token_literal());
                            }

                        } default: {
                            throw std::invalid_argument("Expect identifier\n");
                            return false;
                        }
                    }

                    if(!loadArg1) {

                        switch(operation) {
                            case token::TOKEN_IDENTIFIER::sPlus: {
                                architecture::instruction_generator::add(arg1R, arg1R, arg1R);

                                break;
                            } case token::TOKEN_IDENTIFIER::sMinus: {
                                architecture::instruction_generator::sub(arg1R, arg1R, arg1R);

                                break;
                            } case token::TOKEN_IDENTIFIER::sMultiply: {
                                architecture::instruction_generator::mul(arg1R, arg1R, arg1R);

                                break;
                            } case token::TOKEN_IDENTIFIER::sDivide: {
                                architecture::instruction_generator::div(arg1R, arg1R, arg1R);

                                break;

                            } default: {
                                throw std::invalid_argument("Invalid operator\n");
                                return false;
                            }
                        }
                    }
                    
                }

                expectSymbol = !expectSymbol;
                i++;
            }
            exit:


            return true;
        }

        static bool parse_kw_if(std::vector<token::Token> &tokenStream) {
            //IF X == Y ... END
            expect(tokenStream, token::TOKEN_IDENTIFIER::kwIF);
            i++;

            expect(tokenStream, token::TOKEN_IDENTIFIER::IDENTIFIER);
            symboltable::SymbolTable::search_for(tokenStream[i].get_token_literal());
            size_t arg1 = i;
            i++;


            expect(tokenStream, {token::TOKEN_IDENTIFIER::sEqualTo, token::TOKEN_IDENTIFIER::sGreaterThan});
            symboltable::SymbolTable::search_for(tokenStream[i].get_token_literal());
            size_t comparator = i;
            i++;


            expect(tokenStream, token::TOKEN_IDENTIFIER::IDENTIFIER);
            symboltable::SymbolTable::search_for(tokenStream[i].get_token_literal());
            size_t arg2 = i;
            i++;

            std::string str = "if_" + std::to_string(jReturnIdx);
            jumpReturnAddress.push(str);

            std::string instruction;
            size_t arg1R = register_allocator::RegisterAllocator::load(
                tokenStream[arg1].get_token_literal()
            );

            size_t arg2R = register_allocator::RegisterAllocator::load(
                tokenStream[arg2].get_token_literal()
            );

            switch(tokenStream[comparator].get_token_identifier()) {
                case token::sEqualTo: {
                    std::string label = "if" + std::to_string(jReturnIdx);
                    instruction = architecture::instruction_generator::equal_to(arg1R, arg2R, label);
                    std::cout << instruction;
                    break;
                } case token::sGreaterThan: {
                    std::string label = "if" + std::to_string(jReturnIdx);
                    instruction = architecture::instruction_generator::greater_than(arg1R, arg2R, label);
                    std::cout << instruction;
                    break;
                } default: {
                    throw std::invalid_argument("Invalid comparator\n");
                }
            }

            return true;
        }


        static bool parse_kw_end(std::vector<token::Token> &tokenStream) {
            //END

            if(jumpReturnAddress.size() == 0) {
                throw std::invalid_argument("Expect jump before end\n");
            }
            std::string instruction = architecture::instruction_generator::label(jumpReturnAddress.top());
            jumpReturnAddress.pop();
            std::cout << instruction;

            return true;
        }

        static bool parse_kw_label(std::vector<token::Token> &tokenStream) {
            //LABEL X
            std::string instruction = architecture::instruction_generator::label(tokenStream[i].get_token_literal());
            symboltable::SymbolTable::register_identifier(tokenStream[i].get_token_literal());
            i++;

            std::cout << instruction;

            return true;
        }

        static bool parse_kw_goto(std::vector<token::Token> &tokenStream) {
            //GOTO X = ...
            std::string instruction = architecture::instruction_generator::go_to("_" + tokenStream[i].get_token_literal());
            i++;

            std::cout << instruction;

            return true;
        }

        public:
        static bool parse(std::vector<token::Token> &tokenStream) {

            token::Token &current = tokenStream.front();
            size_t i = 0;
            while(current.get_token_identifier() != token::TOKEN_IDENTIFIER::NONE) {

                current = tokenStream[i];
                i++;
                switch(current.get_token_identifier()) {
                    case token::TOKEN_IDENTIFIER::kwDEC: {

                        if(!parse_kw_dec(tokenStream)) {
                            return false;
                        }

                        break;
                    } case token::TOKEN_IDENTIFIER::kwIF: {

                        if(!parse_kw_if(tokenStream)) {
                            return false;
                        }

                        break;

                    } case token::TOKEN_IDENTIFIER::kwEND: {

                        if(!parse_kw_end(tokenStream)) {
                            return false;
                        }

                        break;

                    } case token::TOKEN_IDENTIFIER::kwLABEL: {

                        if(!parse_kw_label(tokenStream)) {
                            return false;
                        }

                        break;
                    } case token::TOKEN_IDENTIFIER::kwGOTO: {

                        if(!parse_kw_goto(tokenStream)) {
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

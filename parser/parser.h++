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
    size_t idx = 0;

    class Parser {
        private:
        static bool expect(const std::vector<token::Token> &tokenStream, const token::TOKEN_IDENTIFIER expected) {

            if(tokenStream[idx].get_token_identifier() == expected) {
                return true;
            } else {
                throw std::invalid_argument("Expected: " + token::Token::decode_token_identifier(expected) +  
                " but found " + token::Token::decode_token_identifier(tokenStream[idx].get_token_identifier()));
                return false;
            }

            return true;
        }

        static bool expect(const std::vector<token::Token> &tokenStream, const std::vector<token::TOKEN_IDENTIFIER> &expected) {

            auto it = std::find(expected.begin(), expected.end(), tokenStream[idx].get_token_identifier());
            if(it != expected.end()) {
                return true;

            } else {
                throw std::invalid_argument("Expected" + token::Token::decode_token_identifier(expected.front()) +  
                " but found " + token::Token::decode_token_identifier(tokenStream[idx].get_token_identifier()));
                return false;
            }

            return true;
        }

        static bool parse_kw_dec(std::vector<token::Token> &tokenStream) {
            //DEC X = 10 + ...
            expect(tokenStream, token::TOKEN_IDENTIFIER::IDENTIFIER);
            const std::string &identifier = tokenStream[idx].get_string();
            symboltable::SymbolTable::register_identifier(tokenStream[idx].get_string());
            idx++;
            expect(tokenStream, token::TOKEN_IDENTIFIER::sEquals);
            idx++;

            register_allocator::RegisterAllocator::free_register(0);

            token::TOKEN_IDENTIFIER operation = token::TOKEN_IDENTIFIER::sPlus;
            bool expectSymbol = false;
            size_t arg1R = 0;
            size_t arg2R = 1;
            std::string instruction;
            instruction = architecture::instruction_generator::imm(0, "0");
            std::cout << instruction; //Optimiser will clean this up eventually
            while(idx < tokenStream.size()) {
                token::Token &token = tokenStream[idx];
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
                            symboltable::SymbolTable::search_for(token.get_string());
                            arg2R = register_allocator::RegisterAllocator::load(token.get_string());

                            break;

                        } case token::TOKEN_IDENTIFIER::litINT: {
                            register_allocator::RegisterAllocator::free_register(arg2R);
                            instruction = architecture::instruction_generator::imm(arg2R, token.get_string());
                            std::cout << instruction;
                            break;
                        } default: {
                            throw std::invalid_argument("Expect identifier\n");
                            return false;
                        }
                    }

                    if(operation != token::TOKEN_IDENTIFIER::NONE) {

                        switch(operation) {
                            case token::TOKEN_IDENTIFIER::sPlus: {
                                instruction = architecture::instruction_generator::add(arg1R, arg1R, arg2R);

                                break;
                            } case token::TOKEN_IDENTIFIER::sMinus: {
                                instruction = architecture::instruction_generator::sub(arg1R, arg1R, arg2R);

                                break;
                            } case token::TOKEN_IDENTIFIER::sMultiply: {
                                instruction = architecture::instruction_generator::mul(arg1R, arg1R, arg2R);

                                break;
                            } case token::TOKEN_IDENTIFIER::sDivide: {
                                instruction = architecture::instruction_generator::div(arg1R, arg1R, arg2R);

                                break;

                            } default: {
                                throw std::invalid_argument("Invalid operator\n");
                                return false;
                            }
                        }
                        std::cout << instruction;
                    }
                    
                }

                expectSymbol = !expectSymbol;
                idx++;
            }
            exit:
                register_allocator::RegisterAllocator::tie_to_register(identifier, 0);
                return true;


            return true;
        }

        static bool parse_kw_if(std::vector<token::Token> &tokenStream) {
            //IF X == Y ... END

            expect(tokenStream, token::TOKEN_IDENTIFIER::IDENTIFIER);
            symboltable::SymbolTable::search_for(tokenStream[idx].get_string());
            size_t arg1 = idx;
            idx++;


            expect(tokenStream, {token::TOKEN_IDENTIFIER::sEqualTo, token::TOKEN_IDENTIFIER::sGreaterThan});
            size_t comparator = idx;
            idx++;


            expect(tokenStream, token::TOKEN_IDENTIFIER::IDENTIFIER);
            symboltable::SymbolTable::search_for(tokenStream[idx].get_string());
            size_t arg2 = idx;
            idx++;

            std::string str = "if_" + std::to_string(jReturnIdx);
            jumpReturnAddress.push(str);

            std::string instruction;
            size_t arg1R = register_allocator::RegisterAllocator::load(
                tokenStream[arg1].get_string(), SIZE_MAX
            );

            size_t arg2R = register_allocator::RegisterAllocator::load(
                tokenStream[arg2].get_string(), arg1R
            );
            register_allocator::RegisterAllocator::flush_registers();
            switch(tokenStream[comparator].get_token_identifier()) {
                case token::sEqualTo: {
                    std::string label = "if_" + std::to_string(jReturnIdx);
                    instruction = architecture::instruction_generator::equal_to(arg1R, arg2R, label);
                    std::cout << instruction;
                    break;
                } case token::sGreaterThan: {
                    std::string label = "if_" + std::to_string(jReturnIdx);
                    instruction = architecture::instruction_generator::greater_than(arg1R, arg2R, label);
                    std::cout << instruction;
                    break;
                } default: {
                    throw std::invalid_argument("Invalid comparator\n");
                }
            }
            jReturnIdx++;
            return true;
        }


        static bool parse_kw_end(std::vector<token::Token> &tokenStream) {
            //END

            if(jumpReturnAddress.size() == 0) {
                throw std::invalid_argument("Expect jump before end\n");
            }
            register_allocator::RegisterAllocator::flush_registers();
            std::string instruction = architecture::instruction_generator::label(jumpReturnAddress.top());
            jumpReturnAddress.pop();
            std::cout << instruction;

            return true;
        }

        static bool parse_kw_label(std::vector<token::Token> &tokenStream) {
            //LABEL X
            register_allocator::RegisterAllocator::flush_registers();            
            std::string instruction = architecture::instruction_generator::label("_" + tokenStream[idx].get_string());
            symboltable::SymbolTable::register_identifier(tokenStream[idx].get_string());
            idx++;

            std::cout << instruction;

            return true;
        }

        static bool parse_kw_goto(std::vector<token::Token> &tokenStream) {
            //GOTO X = ...
            register_allocator::RegisterAllocator::flush_registers();            
            std::string instruction = architecture::instruction_generator::go_to("_" + tokenStream[idx].get_string());
            idx++;

            std::cout << instruction;

            return true;
        }

        public:
        static bool parse(std::vector<token::Token> &tokenStream) {

            while(idx < tokenStream.size()) {
                const token::Token &current = tokenStream[idx];

                if(current.get_token_identifier() == token::TOKEN_IDENTIFIER::END_OF_FILE) {
                    break;
                }

                idx++;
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

                        std::cout << "Parser expected expression, got: " << token::Token::decode_token_identifier(current.get_token_identifier()) + "\n";
                        return false;
                        break;
                    }

                }

            }
            register_allocator::RegisterAllocator::flush_registers();
            return true;
        }

    };
};


#endif

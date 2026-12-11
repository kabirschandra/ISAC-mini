#ifndef TOKENISER_HPP
#define TOKENISER_HPP
#include "tokens.h++"
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

namespace tokeniser {

    class Tokeniser {
        private:
        std::vector<token::Token> tokens;
        size_t idx; //Tokeniser index


        public:

        Tokeniser(const std::string &stream) {
            this->idx = 0;
            size_t idx = 0;



            char currentChar = stream[idx];
            while(currentChar) {
                std::string currentStr = "";
                token::TOKEN_IDENTIFIER currentIdentifier = token::TOKEN_IDENTIFIER::INVALID;

                bool containsNumbers = false;
                bool containsLetters = false;
                bool containsSymbols = false;
                bool onlyContainsSpaces = true;

                while(true) {
                    currentChar = stream[idx];

                    if(!containsNumbers && !containsLetters && containsSymbols) { //Symbol
                        if(!ispunct(currentChar)) {

                            currentIdentifier = token::Token::decode_token_literal(currentStr);
                            if(currentIdentifier == token::TOKEN_IDENTIFIER::INVALID) {
                                throw std::invalid_argument("Unrecognised symbol: '" + currentStr + "'\n");
                            }

                            #ifdef NDEBUG
                            currentStr.clear();
                            #endif

                            break;
                        }

                    } else if(containsNumbers && !containsLetters && !containsSymbols) { //Number
                        if(!isdigit(currentChar)) {
                            currentIdentifier = token::TOKEN_IDENTIFIER::litINT;
                            break;
                        }

                    } else if(containsLetters && !containsSymbols) { //Keyword or identifier
                        if(!isdigit(currentChar) && !isalpha(currentChar)) {

                            currentIdentifier = token::Token::decode_token_literal(currentStr);
                            if(currentIdentifier == token::TOKEN_IDENTIFIER::INVALID) {
                                currentIdentifier = token::TOKEN_IDENTIFIER::IDENTIFIER;

                            } else {
                                #ifdef NDEBUG
                                currentStr.clear();
                                #endif
                            }
                            break;
                        }

                    } else if(onlyContainsSpaces) {
                        if(!currentChar) {
                            break;
                        }
                    }


                    if(!isspace(currentChar)) {
                        onlyContainsSpaces = false;
                    }
                    if(isdigit(currentChar)) {
                        containsNumbers = true;
                    } else if(isalpha(currentChar)) {
                        containsLetters = true;
                    } else if(ispunct(currentChar)) {
                        containsSymbols = true;
                    }

                    idx++;
                    if(!isspace(currentChar)) {
                        currentStr += currentChar;
                    }
                }

                if(!onlyContainsSpaces) {
                    this->tokens.emplace_back(currentIdentifier, currentStr);
                }
            }

            this->tokens.emplace_back(token::TOKEN_IDENTIFIER::END_OF_FILE, "");

        }   

        const std::vector<token::Token> &get_tokens(void) {
            return this->tokens;
        }


        const size_t get_idx(void) {
            return this->idx;
        }


        const token::Token &peek(int offset) {

            if(offset > this->idx) { //Underflow
                throw std::invalid_argument("Token peek underflow. [idx, offset] = [" + std::to_string(this->idx) + ", " + std::to_string(offset) + "]");
            } else if(this->idx + offset >= tokens.size()) { //Overflow
                throw std::invalid_argument("Token peek overflow. [idx, offset, nTokens] = [" + std::to_string(this->idx) + ", " + std::to_string(offset) + ", " + std::to_string(this->tokens.size()) + "]");
            }

            return this->tokens[this->idx + offset];
        }


        const token::Token &peek_next(void) {
            return this->peek(1);
        }

        const token::Token &consume_next(void) {
            return this->tokens[this->idx++];
        }

        bool expect(token::TOKEN_IDENTIFIER expectedIdentifier) {
            if(this->tokens[this->idx].get_token_identifier() == expectedIdentifier) {
                return true;

            } else {
                return false;
            }
            return false;
        }

        void clear(void) {
            tokens.clear();
            return;
        }

    };
};


#endif // TOKENISER_HPP


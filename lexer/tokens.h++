#ifndef TOKENS_HPP
#define TOKENS_HPP
#include <string>
#include <iostream>
#include <vector>

namespace token {

    enum TOKEN_IDENTIFIER : int {
        INVALID = -1,
        NONE,

        // Keywords
        kwDEC,
        kwSET,
        kwIF,
        kwELIF,
        kwELSE,
        kwWHILE,
        kwFUN,
        kwRET,

        // Symbols
        sPlus,
        sMinus,
        sMultiply,
        sDivide,
        sGreaterThan,
        sEqualTo,
        sBraceOpen,
        sBraceClose,
        sCurlyBraceOpen,
        sCurlyBraceClose,
        sEquals,

        // Literals
        litINT,

        // Other
        IDENTIFIER,
        END_OF_FILE
    };



    const std::vector<std::string> TOKEN_LITERAL {

        "NONE",

        // Keywords
        "DEC",
        "SET",
        "IF",
        "ELIF",
        "ELSE",
        "WHILE",
        "FUN",
        "RET",

        // Symbols
        "+",
        "-",
        "*",
        "/",
        ">=",
        "==",
        "(",
        ")",
        "{",
        "}",
        "=",

        // Literals
        "INT_LITERAL",

        // Other
        "IDENTIFIER",
        "END_OF_FILE",

        "INVALID",
    };


    class Token {
        private:
        TOKEN_IDENTIFIER tokenIdentifier;

        std::string string;

        public:
        Token(const TOKEN_IDENTIFIER tokenIdentifier, const std::string &string):
            tokenIdentifier(tokenIdentifier),
            string(string)
        {}

        TOKEN_IDENTIFIER get_token_identifier(void) const {
            return this->tokenIdentifier;
        }

        const std::string &get_token_literal(void) const {
            return decode_token_identifier(this->tokenIdentifier);
        }

        const std::string &get_string(void) const {
            return this->string;
        }


        void disp(void) const {

            std::cout << "Token metadata : " << this << "\n";
            std::cout << "\tToken : "  << this->get_token_literal() << "\n";
            std::cout << "\tString : "  << this->string << "\n\n";

            return;
        }


        static const std::string &decode_token_identifier(const TOKEN_IDENTIFIER tokenIdentifier) {

            const int i = static_cast<int>(tokenIdentifier);

            if(i < 0 || i > static_cast<int>(TOKEN_IDENTIFIER::END_OF_FILE)) {
                return TOKEN_LITERAL.back();
            }

            return TOKEN_LITERAL[i];
        }


        static TOKEN_IDENTIFIER decode_token_literal(const std::string tokenStr) {

            auto it = std::find(token::TOKEN_LITERAL.begin(), token::TOKEN_LITERAL.end(), tokenStr);

            if(it != token::TOKEN_LITERAL.end()) { //Valid symbol
                return static_cast<TOKEN_IDENTIFIER>(std::distance(token::TOKEN_LITERAL.begin(), it));
            } else {
                return TOKEN_IDENTIFIER::INVALID;
            }

            return TOKEN_IDENTIFIER::INVALID;
        }

    };

};


#endif // TOKENS_HPP

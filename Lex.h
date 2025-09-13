#ifndef LEX_H
#define LEX_H

#include "Token.h"
#include <string>

class Lexer {
public:
    explicit Lexer(const std::string &src);
    Token nextToken();
    Token peekToken();
private:
    std::string text;
    size_t pos = 0;
    int line = 1;
    Token lookahead;
    bool haveLookahead = false;

    char peekChar();
    char getChar();
    void skipWhitespace();
    Token lexNumber();
    Token lexIdentOrKeyword();
};

#endif // LEX_H

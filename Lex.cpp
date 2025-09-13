#include "Lex.h"
#include <cctype>

Lexer::Lexer(const std::string &src) {
    text = src;
    pos = 0;
    line = 1;
    haveLookahead = false;
}

char Lexer::peekChar() {
    if(pos >= text.size()) return '\0';
    return text[pos];
}

char Lexer::getChar() {
    if(pos >= text.size()) return '\0';
    char c = text[pos++];
    if(c == '\n') ++line;
    return c;
}

void Lexer::skipWhitespace() {
    for(;;){
        char c = peekChar();
        if(c == '\r') { getChar(); continue; }
        if(c == ' ' || c == '\t') { getChar(); continue; }
        if(c == '\n') { getChar(); return; } // treat newline as token
        break;
    }
}

Token Lexer::lexNumber() {
    int ln = line;
    std::string s;
    while(std::isdigit(peekChar())) s.push_back(getChar());
    return Token(T_NUMBER, s, ln);
}

Token Lexer::lexIdentOrKeyword() {
    int ln = line;
    std::string s;
    char c = peekChar();
    if(std::isalpha(c) || c == '_') {
        s.push_back(getChar());
        while(std::isalnum(peekChar()) || peekChar() == '_') s.push_back(getChar());
    }
    if(s == "int") return Token(T_INT, s, ln);
    return Token(T_IDENT, s, ln);
}

Token Lexer::nextToken() {
    if(haveLookahead){
        haveLookahead = false;
        return lookahead;
    }

    skipWhitespace();

    char c = peekChar();
    if(c == '\0') return Token(T_EOF, "", line);
    if(c == '\n'){ getChar(); return Token(T_NEWLINE, "\\n", line-1); }
    if(std::isdigit(c)) return lexNumber();
    if(std::isalpha(c) || c == '_') return lexIdentOrKeyword();

    int ln = line;
    switch(getChar()){
        case '=': return Token(T_ASSIGN, "=", ln);
        case '+': return Token(T_PLUS, "+", ln);
        case '-': return Token(T_MINUS, "-", ln);
        case '*': return Token(T_MUL, "*", ln);
        case '/': return Token(T_DIV, "/", ln);
        case '(': return Token(T_LPAREN, "(", ln);
        case ')': return Token(T_RPAREN, ")", ln);
        case ',': return Token(T_COMMA, ",", ln);
        default:
            return Token(T_UNKNOWN, std::string(1, text[pos-1]), ln);
    }
}

Token Lexer::peekToken() {
    if(!haveLookahead) {
        lookahead = nextToken();
        haveLookahead = true;
    }
    return lookahead;
}

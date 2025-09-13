#ifndef BNF_H
#define BNF_H

#include "Lex.h"
#include "symbolTable.h"

class Bnf {
public:
    Bnf(Lexer &lx, SymbolTable &st);
    void parseProgram();
private:
    Lexer &lex;
    SymbolTable &sym;
    Token cur;

    void advance();
    bool accept(TokenType t);
    bool expect(TokenType t, const std::string &msg);

    // grammar functions
    void parseStmt();
    void parseDeclaration();
    void parseAssign();
    int parseExpr(bool &ok);
    int parseTerm(bool &ok);
    int parseFactor(bool &ok);
};

#endif // BNF_H

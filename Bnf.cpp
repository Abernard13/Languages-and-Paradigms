#include "Bnf.h"
#include "Globals.h"
#include <iostream>
#include <cstdlib>

Bnf::Bnf(Lexer &lx, SymbolTable &st) : lex(lx), sym(st) {
    advance();
}

void Bnf::advance() {
    cur = lex.nextToken();
}

bool Bnf::accept(TokenType t) {
    if(cur.type == t) { advance(); return true; }
    return false;
}

bool Bnf::expect(TokenType t, const std::string &msg) {
    if(cur.type == t) { advance(); return true; }
    errMsg(cur.line, msg + " (found: " + cur.lexeme + ")");
    // attempt to recover by advancing once
    advance();
    return false;
}

void Bnf::parseProgram() {
    // <program> -> <stmt>{<stmt>}
    while(cur.type != T_EOF) {
        if(cur.type == T_NEWLINE) { advance(); continue; }
        parseStmt();
        // optional newline between statements
        if(cur.type == T_NEWLINE) advance();
    }
}

void Bnf::parseStmt() {
    if(cur.type == T_INT){
        parseDeclaration();
    } else if(cur.type == T_IDENT) {
        parseAssign();
    } else {
        errMsg(cur.line, "Expected declaration or assignment, got '" + cur.lexeme + "'");
        advance();
    }
}

void Bnf::parseDeclaration() {
    // decl -> int <var>{, <var>}
    int ln = cur.line;
    expect(T_INT, "'int' expected");
    // loop over variables
    while(true){
        if(cur.type != T_IDENT){
            errMsg(cur.line, "Identifier expected in declaration");
            // try to recover
            advance();
            return;
        }
        std::string name = cur.lexeme;
        advance();
        std::optional<int> init = std::nullopt;
        if(accept(T_ASSIGN)){
            bool ok = true;
            int val = parseExpr(ok);
            if(!ok){
                errMsg(cur.line, "Invalid initializer expression for '" + name + "'");
            } else {
                init = val;
            }
        }
        if(!sym.declare(name, init)){
            errMsg(ln, "Variable '" + name + "' already declared");
        }
        if(accept(T_COMMA)) {
            continue;
        } else break;
    }
}

void Bnf::parseAssign() {
    // <assign> -> <var> = <expr>
    if(cur.type != T_IDENT) {
        errMsg(cur.line, "Assignment: identifier expected");
        advance();
        return;
    }
    std::string name = cur.lexeme;
    int ln = cur.line;
    advance();
    if(!expect(T_ASSIGN, "Expected '=' in assignment")) return;
    bool ok = true;
    int val = parseExpr(ok);
    if(!ok){
        errMsg(cur.line, "Invalid expression in assignment");
    } else {
        if(!sym.isDeclared(name)){
            errMsg(ln, "Variable '" + name + "' used before declaration");
            // still set it to allow further processing
            sym.setValue(name, val);
        } else {
            sym.setValue(name, val);
        }
    }
}

int Bnf::parseExpr(bool &ok) {
    // <expr> -> <term> { (+ | -) <expr>}
    int lhs = parseTerm(ok);
    if(!ok) return 0;
    while(cur.type == T_PLUS || cur.type == T_MINUS){
        TokenType op = cur.type;
        advance();
        int rhs = parseExpr(ok);
        if(!ok) return 0;
        if(op == T_PLUS) lhs = lhs + rhs;
        else lhs = lhs - rhs;
    }
    return lhs;
}

int Bnf::parseTerm(bool &ok) {
    // <term> -> <factor> { (* | /) <term> }
    int lhs = parseFactor(ok);
    if(!ok) return 0;
    while(cur.type == T_MUL || cur.type == T_DIV){
        TokenType op = cur.type;
        advance();
        int rhs = parseTerm(ok);
        if(!ok) return 0;
        if(op == T_MUL) lhs = lhs * rhs;
        else {
            if(rhs == 0){
                errMsg(cur.line, "Division by zero");
                ok = false; return 0;
            }
            lhs = lhs / rhs;
        }
    }
    return lhs;
}

int Bnf::parseFactor(bool &ok) {
    // <factor> -> <var> | <const> | ( <expr> )
    ok = true;
    if(cur.type == T_NUMBER){
        int val = std::atoi(cur.lexeme.c_str());
        advance();
        return val;
    } else if(cur.type == T_IDENT){
        std::string name = cur.lexeme;
        int ln = cur.line;
        advance();
        if(!sym.isDeclared(name)){
            errMsg(ln, "Variable '" + name + "' used before declaration");
            return 0;
        }
        auto v = sym.getValue(name);
        if(v.has_value()) return v.value();
        return 0; // declared but no value -> default 0
    } else if(cur.type == T_LPAREN){
        advance();
        bool ok2 = true;
        int val = parseExpr(ok2);
        if(!ok2){ ok = false; return 0; }
        if(!expect(T_RPAREN, "Expected ')'")) { ok = false; return 0; }
        return val;
    } else {
        errMsg(cur.line, "Expected number, identifier, or '(' in factor; got '" + cur.lexeme + "'");
        advance();
        ok = false;
        return 0;
    }
}

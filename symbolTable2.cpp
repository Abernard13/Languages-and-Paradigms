#include "symbolTable2.h"
#include <iostream>

void prt(TokenType t) {
    switch(t) {
        case A: std::cout << "A"; break;
        case B: std::cout << "B"; break;
        case C: std::cout << "C"; break;
        case ENDFILE: std::cout << "ENDFILE"; break;
        case UNKNOWN: std::cout << "UNKNOWN"; break;
    }
}

TokenType lookupKeyword(char ch) {
    switch(ch) {
        case 'a': return A;
        case 'b': return B;
        case 'c': return C;
        default: return UNKNOWN;
    }
}

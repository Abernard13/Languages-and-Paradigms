#include <iostream>
#include <fstream>
#include "globals2.h"
#include "symbolTable2.h"

TokenType getToken(std::ifstream &infile) {
    char ch;
    if (!(infile >> std::noskipws >> ch)) return ENDFILE;

    tokenStr = ch;
    return lookupKeyword(ch);
}

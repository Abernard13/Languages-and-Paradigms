#include <iostream>
#include <fstream>
#include <sstream>
#include "globals2.h"
#include "symbolTable2.h"
#include "Q2Tokenizer.h"

TokenType currentToken;

// Forward declarations
void parseS(std::stringstream &lineStream);
void parseA(std::stringstream &lineStream);
void parseB(std::stringstream &lineStream);
void parseC(std::stringstream &lineStream);

// Match current token and advance from lineStream
void match(TokenType t, std::stringstream &lineStream) {
    if (currentToken == t) {
        prt(currentToken);
        std::cout << " ";
        char ch;
        if (!(lineStream >> std::noskipws >> ch)) {
            currentToken = ENDFILE;
        } else {
            tokenStr = ch;
            currentToken = lookupKeyword(ch);
        }
    } else {
        std::cout << "\nRejected: unexpected token '" << tokenStr << "'\n";
        exit(1);
    }
}

// S -> <A><C><B> | <A>
void parseS(std::stringstream &lineStream) {
    parseA(lineStream);
    if (currentToken == C) {
        parseC(lineStream);
        parseB(lineStream);
    }
}

// A -> a<A> | a
void parseA(std::stringstream &lineStream) {
    if (currentToken == A) {
        match(A, lineStream);
        if (currentToken == A) parseA(lineStream);
    } else {
        std::cout << "\nRejected: expected 'a'\n";
        exit(1);
    }
}

// B -> b<B> | b
void parseB(std::stringstream &lineStream) {
    if (currentToken == B) {
        match(B, lineStream);
        if (currentToken == B) parseB(lineStream);
    } else {
        std::cout << "\nRejected: expected 'b'\n";
        exit(1);
    }
}

// C -> c
void parseC(std::stringstream &lineStream) {
    if (currentToken == C) {
        match(C, lineStream);
    } else {
        std::cout << "\nRejected: expected 'c'\n";
        exit(1);
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) { 
        std::cerr << "Usage: " << argv[0] << " <inputfile>\n"; 
        return 1; 
    }

    std::ifstream infile(argv[1]);
    if (!infile) { 
        std::cerr << "Cannot open file.\n"; 
        return 1; 
    }

    std::string line;
    int lineNumber = 0;

    while (std::getline(infile, line)) {
        lineNumber++;
        std::stringstream lineStream(line);

        // Initialize first token
        char ch;
        if (!(lineStream >> std::noskipws >> ch)) {
            currentToken = ENDFILE;
        } else {
            tokenStr = ch;
            currentToken = lookupKeyword(ch);
        }

        std::cout << "Line " << lineNumber << ": ";
        parseS(lineStream);

        if (currentToken != ENDFILE) {
            std::cout << "\nRejected on line: extra tokens remaining\n";
        } else {
            std::cout << "\nAccepted\n";
        }
    }

    return 0;
}

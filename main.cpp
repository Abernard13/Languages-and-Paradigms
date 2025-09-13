#include <fstream>
#include <sstream>
#include <iostream>
#include "Lex.h"
#include "Bnf.h"
#include "symbolTable.h"

std::string slurpFile(const std::string &fname){
    std::ifstream in(fname);
    if(!in) return "";
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

int main(int argc, char **argv){
    std::string fname = "prg.in";
    if(argc > 1) fname = argv[1];
    std::string source = slurpFile(fname);
    if(source.empty()){
        std::cerr << "Unable to open " << fname << std::endl;
        return 1;
    }
    Lexer lx(source);
    SymbolTable sym;
    Bnf parser(lx, sym);
    parser.parseProgram();

    std::cout << "\nParsing complete.\n";
    sym.dump();
    return 0;
}

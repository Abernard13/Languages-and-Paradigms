#include <fstream>
#include <sstream>
#include <iostream>
#include "Q2Token.h"

// forward declare tokenizer and parser classes
class Q2Tokenizer;
class Q2Parser;

#include "Q2Tokenizer.cpp"
#include "Q2Parser.cpp"

std::string slurpFile(const std::string &fname) {
    std::ifstream in(fname);
    if (!in) return "";
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

int main(int argc, char **argv) {
    std::string fname = "prg3.in";
    if (argc > 1) fname = argv[1];

    std::string source = slurpFile(fname);
    if (source.empty()) {
        std::cerr << "Unable to open " << fname << std::endl;
        return 1;
    }

    Q2Tokenizer lx(source);
    Q2Parser parser(lx);
    parser.parseAll();

    return 0;
}

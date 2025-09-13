#include "Globals.h"
#include <iostream>

void errMsg(int line, const std::string &msg){
    std::cerr << "Syntax Error (line " << line << "): " << msg << std::endl;
}

#include "error.h"
#include <iostream>

void error(std::string msg, std::string type, int line, int col)
{
    std::cerr << type << " error at [" << line << ":" << col << "]: " << msg << "\n";
    exit(1);
}
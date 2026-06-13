#include <iostream>
#include <string>

#include "../src/parser.h"

int main() {
    std::string src = R"(
var int x;
var int y;
var bool activo;

x = 10;
y = 0;
activo = true;

while (x > 0 && activo) {
    y = y + x;
    x = x - 1;
    if (y >= 30) {
        activo = false;
    } else {
        print(y);
    }
}
    )";

    Parser parser(src);
    parser.parse();
    std::cout << "Valid program\n";

    return 0;
}

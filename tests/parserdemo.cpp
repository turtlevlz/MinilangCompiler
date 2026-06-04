#include <iostream>
#include "../src/lexer.h"
#include "../src/parser.h"
#include "../src/token.h"

int main()
{
    std::string src = R"(
        var int x = 10;
        var float y = 3.14;
        var string name = "hello";
        var bool flag = true;

        if (x == 10)
        {
            print(name);
        }
        else
        {
            print("goodbye");
        }

        while (x > 0)
        {
            x = x - 1;
        }

        var int z = (x + y) * 2;
    )";

    Parser parser(src);
    parser.parse();
    std::cout << "Valid program\n";

    return 0;
}
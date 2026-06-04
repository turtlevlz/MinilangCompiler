#include <iostream>
#include "../src/lexer.h"
#include "../src/token.h"

int main()
{
    // lexer demo

    std::string src = R"(
        var int x = 10;
        var float y = 3.14;
        var string name = "hello";
        var bool test = true;
        var bool real = false;

        if (x == 10)
        {
            print(name);
        }
        else
        {
            print("goodbye");
        }

        // comment
        while (x > 0)
        {
            x = x - 1;
        }
    )";

    Lexer lexer(src);
    std::vector<Token> tokens = lexer.tokenize();

    const std::string TOKEN_NAMES[] = {
        "RESERVED",
        "ID",
        "INT_LIT",
        "FLOAT_LIT",
        "STRING_LIT",
        "OP_ARIT",
        "OP_RELATE",
        "OP_LOGIC",
        "SYMBOL",
        "UNKNOWN"
    };

    for (const Token& tok : tokens)
    {
        std::cout << "token: " << TOKEN_NAMES[tok.type]
                    << " value: " << tok.value
                    << " line: " << tok.line
                    << " col: " << tok.col
                    << "\n";
    }

    return 0; 
}
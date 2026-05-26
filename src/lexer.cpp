#include <cctype>
#include "error.h"
#include "lexer.h"
#include <string>
#include "token.h"
#include <unordered_set>
#include <vector>

bool isReserved(const std::string& word)
{
    return RESERVED_WORDS.count(word) > 0;
}

Lexer::Lexer(const std::string& source) : src(source), pos(0), line(1), col(1) {};

void Lexer::next()
{
    if (src[pos] == '\n')
    {
        line++;
        col = 1;
    }
    else
    {
        col++;
    }
    pos++;
}

void Lexer::epsilon()
{
    while (pos < src.size() && std::isspace(src[pos]))
    {
        next();
    }
}

Token Lexer::create(TokenType type, std::string value)
{
    return { type, value, line, col};
}

Token Lexer::readWord()
{
    std::string word;

    while (pos < src.size() && (std::isalnum(src[pos]) || src[pos] == '_'))
    {
        word += src[pos];
        next();
    }

    TokenType type = isReserved(word) ? RESERVED : ID;
    return create(type, word);
}

Token Lexer::readNum()
{
    std::string num;

    while (pos < src.size() && std::isdigit(src[pos]))
    {
        num += src[pos];
        next();
    }

    if (pos < src.size() && src[pos] == '.' && (pos + 1) < src.size() && std::isdigit(src[pos + 1]))
    {
        num += src[pos];
        next();

        while (pos < src.size() && std::isdigit(src[pos]))
        {
            num += src[pos];
            next();
        }

        return create(FLOAT_LIT, num);
    }

    return create(INT_LIT, num); 
}

Token Lexer::readStr()
{
    std::string str;
    int strLine = line, strCol = col;
    next();

    while (pos < src.size() && src[pos] != '"')
    {
        str += src[pos];
        next();
    }

    if (pos < src.size() && src[pos] == '"')
    {
        next();
    }
    else
    {
        error("Unclosed string starting at: [" + std::to_string(strLine) + ":" + std::to_string(strCol) + "]",
        "Lexical", line, col);
        return create(UNKNOWN, str);
    }

    return create(STRING_LIT, str);
}

Token Lexer::readOp()
{
    std::string op;
    op += src[pos];
    next();

    if (pos < src.size())
    {
        std::string twoChar = op + src[pos];

        if (LOGIC_OP.count(twoChar) || RELATE_OP.count(twoChar))
        {
            op = twoChar;
            next();
        }
    }

    if (ARITH_OP.count(op)) return create(OP_ARITH, op);
    if (RELATE_OP.count(op)) return create(OP_RELATE, op);
    if (LOGIC_OP.count(op)) return create(OP_LOGIC, op);

    error("Unrecognized operator '" + op + "'", "Lexical", line, col);
    return create(UNKNOWN, op);
}

Token Lexer::readSym()
{
    std::string sym;
    sym += src[pos];
    next();

    if (SYMBOL.count(sym)) return create(SYMBOLS, sym);

    error("Unrecognized character '" + sym + "'", "Lexical", line, col);
    return create(UNKNOWN, sym);
}

std::vector<Token> Lexer::tokenize()
{
    std::vector<Token> tokens;
    
    while (pos < src.size())
    {
        epsilon();

        if (pos >= src.size()) break;

        char c = src[pos];

        if (std::isalpha(c) || c == '_')
        {
            tokens.push_back(readWord());
        }
        else if (std::isdigit(c))
        {
            tokens.push_back(readNum());
        }
        else if (c == '"')
        {
            tokens.push_back(readStr());
        }
        else if(c == '/' && pos + 1 < src.size() && src[pos + 1] == '/')
        {
            while (pos < src.size() && src[pos] != '\n')
            {
                next();
            }
        }
        else if (
            c == '+' || c == '-' || c == '*' || c == '/' || c == '<' ||
            c == '>' || c == '!' || c == '&' || c == '|' ||
            (c == '=' && (pos + 1) < src.size() && src[pos + 1] == '=') 
        )
        {
            tokens.push_back(readOp());
        }
        else
        {
            tokens.push_back(readSym());
        }
    }

    return tokens;
}

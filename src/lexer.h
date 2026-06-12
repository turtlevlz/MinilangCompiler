#pragma once
#include "./token.h"
#include <string>
#include <unordered_set>
#include <vector>

const std::unordered_set<std::string> RESERVED_WORDS = {
    "var",  "int",   "float", "bool", "string", "if",
    "else", "while", "print", "true", "false"};

const std::unordered_set<std::string> ARITH_OP = {"+", "-", "*", "/"};
const std::unordered_set<std::string> RELATE_OP = {"<",  "<=", ">",
                                                   ">=", "==", "!="};
const std::unordered_set<std::string> LOGIC_OP = {"&&", "||", "!"};
const std::unordered_set<std::string> SYMBOL = {"(", ")", "{", "}", ";", "="};

class Lexer {
  private:
    std::string src;
    int pos, line, col;

    void next();
    void epsilon();
    Token create(TokenType type, std::string val);
    Token readWord();
    Token readNum();
    Token readStr();
    Token readOp();
    Token readSym();

  public:
    Lexer(const std::string &src);
    Token nextToken();
    std::vector<Token> tokenize();
};

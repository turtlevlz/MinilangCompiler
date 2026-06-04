#pragma once
#include "lexer.h"
#include <string>
#include "token.h"
#include <vector>

class Parser
{
    private:
    Lexer lexer;
    Token current;
    
    void match(TokenType expected, std::string label);

    void parseProgram();
    void parseItemList();
    void parseItem();
    void parseDeclaration();
    void parseType();
    void parseStatement();
    void parseBlock();
    void parseAssign();
    void parsePrint();
    void parseIfStmt();
    void parseElsePart();
    void parseWhileStmt();
    void parseExpr();
    void parseLogicOR();
    void parseLogicAND();
    void parseEquality();
    void parseRelation();
    void parseTerm();
    void parseFactor();
    void parseUnary();
    void parsePrimary();

    public:
    Parser(const std::string& src);
    void parse();
};
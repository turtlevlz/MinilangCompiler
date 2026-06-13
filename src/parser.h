#pragma once
#include <string>
#include <vector>

#include "ast.h"
#include "lexer.h"
#include "token.h"

class Parser {
  private:
    Lexer lexer;
    Token current;

    void match(TokenType expected, std::string label);

    programNode *parseProgram();
    void parseItemList(std::vector<Node *> &items);
    Node *parseItem();
    declNode *parseDeclaration();
    void parseType();
    Node *parseStatement();
    blockNode *parseBlock();
    assignNode *parseAssign();
    printNode *parsePrint();
    ifNode *parseIfStmt();
    Node *parseElsePart();
    whileNode *parseWhileStmt();
    Node *parseExpr();
    Node *parseLogicOR();
    Node *parseLogicAND();
    Node *parseEquality();
    Node *parseRelation();
    Node *parseTerm();
    Node *parseFactor();
    Node *parseUnary();
    Node *parsePrimary();

  public:
    Parser(const std::string &src);
    programNode *parse();
};

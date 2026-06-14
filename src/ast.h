#pragma once
#include <string>
#include <vector>

#include "token.h"

class Node {
  public:
    virtual ~Node() = default;
};

class programNode : public Node {
  public:
    std::vector<Node *> items;
    ~programNode() {
        for (Node *item : items) {
            delete item;
        }
    }
};

class declNode : public Node {
  public:
    std::string type;
    std::string name;
};

class assignNode : public Node {
  public:
    std::string name;
    Node *value;
    ~assignNode() { delete value; }
};

class printNode : public Node {
  public:
    Node *value;
    ~printNode() { delete value; }
};

class ifNode : public Node {
  public:
    Node *condition;
    Node *thenBlock;
    Node *elseBlock;
    ~ifNode() {
        delete condition;
        delete thenBlock;
        delete elseBlock;
    }
};

class whileNode : public Node {
  public:
    Node *condition;
    Node *bodyBlock;
    ~whileNode() {
        delete condition;
        delete bodyBlock;
    }
};

class blockNode : public Node {
  public:
    std::vector<Node *> statements;
    ~blockNode() {
        for (Node *statement : statements) {
            delete statement;
        }
    }
};

class binaryOpNode : public Node {
  public:
    std::string op;
    Node *left;
    Node *right;
    ~binaryOpNode() {
        delete left;
        delete right;
    }
};

class unaryOpNode : public Node {
  public:
    std::string op;
    Node *expression;
    ~unaryOpNode() { delete expression; }
};

class literalNode : public Node {
  public:
    std::string value;
    TokenType type;
};

class identifierNode : public Node {
  public:
    std::string name;
};

void prettyPrintAST(Node *node, int depth = 0);

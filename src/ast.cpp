#include "ast.h"

#include <iostream>
#include <string>

void prettyPrintAST(Node *node, int depth) {
    if (node == nullptr)
        return;

    std::string indent(depth * 2, ' ');

    if (programNode *n = dynamic_cast<programNode *>(node)) {
        std::cout << indent << "Program\n";
        for (Node *item : n->items)
            prettyPrintAST(item, depth + 1);
    } else if (declNode *n = dynamic_cast<declNode *>(node)) {
        std::cout << indent << "Decl: " << n->type << " " << n->name << "\n";
    } else if (assignNode *n = dynamic_cast<assignNode *>(node)) {
        std::cout << indent << "Assign: " << n->name << "\n";
        prettyPrintAST(n->value, depth + 1);
    } else if (printNode *n = dynamic_cast<printNode *>(node)) {
        std::cout << indent << "Print\n";
        prettyPrintAST(n->value, depth + 1);
    } else if (ifNode *n = dynamic_cast<ifNode *>(node)) {
        std::cout << indent << "If\n";
        std::cout << indent << "   condition:\n";
        prettyPrintAST(n->condition, depth + 2);
        std::cout << indent << "    then:\n";
        prettyPrintAST(n->thenBlock, depth + 2);
        if (n->elseBlock != nullptr) {
            std::cout << indent << "    else:\n";
            prettyPrintAST(n->elseBlock, depth + 2);
        }
    } else if (whileNode *n = dynamic_cast<whileNode *>(node)) {
        std::cout << indent << "While condition:\n";
        prettyPrintAST(n->condition, depth + 2);
        std::cout << indent << "    body:\n";
        prettyPrintAST(n->bodyBlock, depth + 2);
    } else if (binaryOpNode *n = dynamic_cast<binaryOpNode *>(node)) {
        std::cout << indent << "BinaryOp: " << n->op << "\n";
        prettyPrintAST(n->left, depth + 1);
        prettyPrintAST(n->right, depth + 1);
    } else if (unaryOpNode *n = dynamic_cast<unaryOpNode *>(node)) {
        std::cout << indent << "UnrryOp: " << n->op << "\n";
        prettyPrintAST(n->expression, depth + 1);
    } else if (literalNode *n = dynamic_cast<literalNode *>(node)) {
        std::cout << indent << "Literal: " << n->value << "\n";
    } else if (identifierNode *n = dynamic_cast<identifierNode *>(node)) {
        std::cout << indent << "Identifier: " << n->name << "\n";
    } else if (blockNode *n = dynamic_cast<blockNode *>(node)) {
        for (Node *stmt : n->statements)
            prettyPrintAST(stmt, depth);
    }
}

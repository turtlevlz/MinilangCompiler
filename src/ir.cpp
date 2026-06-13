#include "ir.h"

#include <string>
#include <vector>

#include "error.h"

std::string IR::newTemp() {
    std::string temp = "t" + std::to_string(tempCount);
    tempCount++;
    return temp;
}

std::string IR::newLabel() {
    std::string label = "L" + std::to_string(labelCount);
    labelCount++;
    return label;
}

void IR::generateProgram(programNode *node) {
    for (Node *n : node->items) {
        generateItem(n);
    }
}

void IR::generateItem(Node *node) {
    if (declNode *d = dynamic_cast<declNode *>(node))
        generateDecl(d);
    else if (assignNode *a = dynamic_cast<assignNode *>(node))
        generateAssign(a);
    else if (printNode *p = dynamic_cast<printNode *>(node))
        generatePrint(p);
    else if (ifNode *f = dynamic_cast<ifNode *>(node))
        generateIf(f);
    else if (whileNode *w = dynamic_cast<whileNode *>(node))
        generateWhile(w);
    else if (blockNode *b = dynamic_cast<blockNode *>(node))
        generateBlock(b);
}

void IR::generateDecl(declNode *node) {
    instruction ins;
    ins.type = INS_DECL;
    ins.source1 = node->type;
    ins.source2 = "";
    ins.destination = node->name;
    instructions.push_back(ins);
}

void IR::generateAssign(assignNode *node) {
    instruction ins;
    ins.type = INS_COPY;
    ins.source1 = generateExpr(node->value);
    ins.source2 = "";
    ins.destination = node->name;
    instructions.push_back(ins);
}

void IR::generatePrint(printNode *node) {
    instruction ins;
    ins.type = INS_PRINT;
    ins.source1 = generateExpr(node->value);
    ins.source2 = "";
    ins.destination = "";
    instructions.push_back(ins);
}

void IR::generateIf(ifNode *node) {
    std::string label1 = newLabel();
    std::string label2 = newLabel();

    instruction conditionIns;
    conditionIns.type = INS_IF_FALSE_GOTO;
    conditionIns.source1 = generateExpr(node->condition);
    conditionIns.source2 = "";
    conditionIns.destination = label1;
    instructions.push_back(conditionIns);
    if (blockNode *b = dynamic_cast<blockNode *>(node->thenBlock))
        generateBlock(b);

    instruction gotoIns;
    gotoIns.type = INS_GOTO;
    gotoIns.source1 = "";
    gotoIns.source2 = "";
    gotoIns.destination = label2;
    instructions.push_back(gotoIns);

    instruction labelIns;
    labelIns.type = INS_LABEL;
    labelIns.source1 = "";
    labelIns.source2 = "";
    labelIns.destination = label1;
    instructions.push_back(labelIns);

    if (node->elseBlock != nullptr) {
        if (blockNode *b = dynamic_cast<blockNode *>(node->elseBlock))
            generateBlock(b);
    }

    instruction endIns;
    endIns.type = INS_LABEL;
    endIns.source1 = "";
    endIns.source2 = "";
    endIns.destination = label2;
    instructions.push_back(endIns);
}

void IR::generateWhile(whileNode *node) {
    std::string label1 = newLabel();
    std::string label2 = newLabel();

    instruction conditionIns;
    conditionIns.type = INS_LABEL;
    conditionIns.source1 = "";
    conditionIns.source2 = "";
    conditionIns.destination = label1;
    instructions.push_back(conditionIns);

    instruction exitIns;
    exitIns.type = INS_IF_FALSE_GOTO;
    exitIns.source1 = generateExpr(node->condition);
    exitIns.source2 = "";
    exitIns.destination = label2;
    instructions.push_back(exitIns);
    if (blockNode *b = dynamic_cast<blockNode *>(node->bodyBlock))
        generateBlock(b);

    instruction loopIns;
    loopIns.type = INS_GOTO;
    loopIns.source1 = "";
    loopIns.source2 = "";
    loopIns.destination = label1;
    instructions.push_back(loopIns);

    instruction endIns;
    endIns.type = INS_LABEL;
    endIns.source1 = "";
    endIns.source2 = "";
    endIns.destination = label2;
    instructions.push_back(endIns);
}

void IR::generateBlock(blockNode *node) {
    for (Node *n : node->statements) {
        generateItem(n);
    }
}

std::string IR::generateExpr(Node *node) {
    if (binaryOpNode *n = dynamic_cast<binaryOpNode *>(node)) {
        instruction ins;
        if (n->op == "+")
            ins.type = INS_ADD;
        else if (n->op == "-")
            ins.type = INS_SUB;
        else if (n->op == "*")
            ins.type = INS_MUL;
        else if (n->op == "/")
            ins.type = INS_DIV;
        else if (n->op == "&&")
            ins.type = INS_AND;
        else if (n->op == "||")
            ins.type = INS_OR;
        else if (n->op == "==")
            ins.type = INS_EQUAL;
        else if (n->op == "!=")
            ins.type = INS_NOT_EQUAL;
        else if (n->op == "<")
            ins.type = INS_LESS;
        else if (n->op == ">")
            ins.type = INS_GREATER;
        else if (n->op == "<=")
            ins.type = INS_LESS_EQUAL;
        else if (n->op == ">=")
            ins.type = INS_GREATER_EQUAL;

        ins.source1 = generateExpr(n->left);
        ins.source2 = generateExpr(n->right);
        ins.destination = newTemp();
        instructions.push_back(ins);

        return ins.destination;
    } else if (unaryOpNode *n = dynamic_cast<unaryOpNode *>(node)) {
        instruction ins;
        ins.type = (n->op == "-") ? INS_NEGATE : INS_NOT;
        ins.source1 = generateExpr(n->expression);
        ins.destination = newTemp();
        instructions.push_back(ins);
        return ins.destination;
    } else if (literalNode *n = dynamic_cast<literalNode *>(node)) {
        return n->value;
    } else if (identifierNode *n = dynamic_cast<identifierNode *>(node)) {
        return n->name;
    } else {
        error("Unkown expression node", "IR", 0, 0);
        return "";
    }
}

std::vector<instruction> IR::generate() {
    generateProgram(root);
    return instructions;
}

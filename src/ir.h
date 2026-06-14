#pragma once
#include <string>
#include <vector>

#include "ast.h"

enum TACInstructionType {
    INS_COPY,          // dst = src
    INS_NEGATE,        // dst = -src
    INS_DECL,          // Declare a varible with type
    INS_PRINT,         // print(src)
                       // Binary Operations
    INS_ADD,           // dst = src1 + src2
    INS_SUB,           // dst = src1 - src2
    INS_MUL,           // dst = src1 * src2
    INS_DIV,           // dst = src1 / src2
                       // Logical Operators
    INS_NOT,           // dst = !src
    INS_AND,           // dst = src1 && src2
    INS_OR,            // dst = src1 || src2
                       // Relational Operators
    INS_LESS,          // dst = src1 < src2
    INS_GREATER,       // dst = src1 > src2
    INS_LESS_EQUAL,    // dst = src1 <= src2
    INS_GREATER_EQUAL, // dst = src1 >= src2
    INS_EQUAL,         // dst = src1 == src2
    INS_NOT_EQUAL,     // dst = src1 != src2
                       // Control Flow
    INS_LABEL,         // Code label
    INS_GOTO,          // Unconditional jump
    INS_IF_FALSE_GOTO  // Conditional jump if condition is false
};

struct instruction {
    TACInstructionType type;
    std::string destination;
    std::string source1;
    std::string source2;
};

const std::string INS_NAMES[] = {
    "INS_COPY",    "INS_NEGATE",       "INS_DECL",
    "INS_PRINT",   "INS_ADD",          "INS_SUB",
    "INS_MUL",     "INS_DIV",          "INS_NOT",
    "INS_AND",     "INS_OR",           "INS_LESS",
    "INS_GREATER", "INS_LESS_EQUAL",   "INS_GREATER_EQUAL",
    "INS_EQUAL",   "INS_NOT_EQUAL",    "INS_LABEL",
    "INS_GOTO",    "INS_IF_FALSE_GOTO"};

class IR {
  private:
    std::vector<instruction> instructions;
    programNode *root;
    int tempCount;
    int labelCount;

    std::string newTemp();
    std::string newLabel();

    void generateProgram(programNode *program);
    void generateItem(Node *node);
    void generateDecl(declNode *declaration);
    void generateAssign(assignNode *assign);
    void generatePrint(printNode *print);
    void generateIf(ifNode *ifstmt);
    void generateWhile(whileNode *whilestmt);
    void generateBlock(blockNode *block);
    std::string generateExpr(Node *node);

  public:
    IR(programNode *root) : root(root), tempCount(0), labelCount(0) {}
    std::vector<instruction> generate();
    void prettyPrintIR(std::vector<instruction> &instructions);
};

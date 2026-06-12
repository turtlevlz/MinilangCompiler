#include "./parser.h"
#include "./error.h"
#include <string>

Parser::Parser(const std::string &source) : lexer(source) {
    current = lexer.nextToken();
}

void Parser::match(TokenType expected, std::string label) {
    bool typeMatch = current.type == expected;
    bool valueMatch = (expected == SYMBOLS || expected == RESERVED)
                          ? current.value == label
                          : true;

    if (typeMatch && valueMatch) {
        current = lexer.nextToken();
    } else {
        error("Expected: " + label + ", got: " +
                  (current.type == END ? "end of file" : current.value),
              "Syntax", current.line, current.col);
    }
}

programNode *Parser::parseProgram() {
    programNode *node = new programNode();
    parseItemList(node->items);
    if (current.type != END) {
        error("Expected end of file, got: " + current.value, "Syntax",
              current.line, current.col);
    }
    return node;
}

void Parser::parseItemList(std::vector<Node *> &items) {
    if (current.type == END ||
        (current.type == SYMBOLS && current.value == "}"))
        return;

    items.push_back(parseItem());
    parseItemList(items);
}

Node *Parser::parseItem() {
    if (current.type == RESERVED && current.value == "var") {
        return parseDeclaration();
    } else {
        return parseStatement();
    }
}

declNode *Parser::parseDeclaration() {
    declNode *node = new declNode();

    match(RESERVED, "var");

    node->type = current.value;
    parseType();

    node->name = current.value;
    match(ID, "id");
    match(SYMBOLS, ";");

    return node;
}

void Parser::parseType() {
    if (current.type == RESERVED &&
        (current.value == "int" || current.value == "float" ||
         current.value == "bool" || current.value == "string")) {
        match(RESERVED, current.value);
    } else {
        error("Expected a type, got: " + current.value, "Syntax", current.line,
              current.col);
    }
}

Node *Parser::parseStatement() {
    if (current.type == ID) {
        assignNode *node = parseAssign();
        match(SYMBOLS, ";");
        return node;
    } else if (current.type == RESERVED && current.value == "print") {
        printNode *node = parsePrint();
        match(SYMBOLS, ";");
        return node;
    } else if (current.type == RESERVED && current.value == "if") {
        return parseIfStmt();
    } else if (current.type == RESERVED && current.value == "while") {
        return parseWhileStmt();
    } else if (current.type == SYMBOLS && current.value == "{") {
        return parseBlock();
    } else {
        error("Expected a statement, got: " + current.value, "Syntax",
              current.line, current.col);
        return nullptr;
    }
}

blockNode *Parser::parseBlock() {
    blockNode *node = new blockNode();
    match(SYMBOLS, "{");
    parseItemList(node->statements);
    match(SYMBOLS, "}");
    return node;
}

assignNode *Parser::parseAssign() {
    assignNode *node = new assignNode();
    node->name = current.value;
    match(ID, "id");
    match(SYMBOLS, "=");
    node->value = parseExpr();
    return node;
}

printNode *Parser::parsePrint() {
    printNode *node = new printNode();
    match(RESERVED, "print");
    match(SYMBOLS, "(");
    node->value = parseExpr();
    match(SYMBOLS, ")");
    return node;
}

ifNode *Parser::parseIfStmt() {
    ifNode *node = new ifNode();
    match(RESERVED, "if");
    match(SYMBOLS, "(");
    node->condition = parseExpr();
    match(SYMBOLS, ")");
    node->thenBlock = parseBlock();
    node->elseBlock = parseElsePart();
    return node;
}

Node *Parser::parseElsePart() {
    if (current.type == RESERVED && current.value == "else") {
        match(RESERVED, "else");
        return parseBlock();
    }
    return nullptr;
}

whileNode *Parser::parseWhileStmt() {
    whileNode *node = new whileNode();
    match(RESERVED, "while");
    match(SYMBOLS, "(");
    node->condition = parseExpr();
    match(SYMBOLS, ")");
    node->bodyBlock = parseBlock();
    return node;
}

Node *Parser::parseExpr() { return parseLogicOR(); }

Node *Parser::parseLogicOR() {
    Node *left = parseLogicAND();

    while (current.type == OP_LOGIC && current.value == "||") {
        binaryOpNode *node = new binaryOpNode();
        node->op = "||";
        node->left = left;
        match(OP_LOGIC, "||");
        node->right = parseLogicAND();
        left = node;
    }
    return left;
}

Node *Parser::parseLogicAND() {
    Node *left = parseEquality();

    while (current.type == OP_LOGIC && current.value == "&&") {
        binaryOpNode *node = new binaryOpNode();
        node->op = "&&";
        node->left = left;
        match(OP_LOGIC, "&&");
        node->right = parseEquality();
        left = node;
    }
    return left;
}

Node *Parser::parseEquality() {
    Node *left = parseRelation();

    if (current.type == OP_RELATE &&
        (current.value == "==" || current.value == "!=")) {
        binaryOpNode *node = new binaryOpNode();
        node->op = current.value;
        node->left = left;
        match(OP_RELATE, current.value);
        node->right = parseRelation();
        return node;
    }
    return left;
}

Node *Parser::parseRelation() {
    Node *left = parseTerm();

    if (current.type == OP_RELATE &&
        (current.value == "<" || current.value == "<=" ||
         current.value == ">" || current.value == ">=")) {
        binaryOpNode *node = new binaryOpNode();
        node->op = current.value;
        node->left = left;
        match(OP_RELATE, current.value);
        node->right = parseTerm();
        return node;
    }
    return left;
}

Node *Parser::parseTerm() {
    Node *left = parseFactor();

    while (current.type == OP_ARITH &&
           (current.value == "+" || current.value == "-")) {
        binaryOpNode *node = new binaryOpNode();
        node->op = current.value;
        node->left = left;
        match(OP_ARITH, current.value);
        node->right = parseFactor();
        left = node;
    }
    return left;
}

Node *Parser::parseFactor() {
    Node *left = parseUnary();

    while (current.type == OP_ARITH &&
           (current.value == "*" || current.value == "/")) {
        binaryOpNode *node = new binaryOpNode();
        node->op = current.value;
        node->left = left;
        match(OP_ARITH, current.value);
        node->right = parseUnary();
        left = node;
    }
    return left;
}

Node *Parser::parseUnary() {
    if (current.type == OP_LOGIC && current.value == "!") {
        unaryOpNode *node = new unaryOpNode();
        node->op = current.value;
        match(OP_LOGIC, "!");
        node->expression = parseUnary();
        return node;
    } else if (current.type == OP_ARITH && current.value == "-") {
        unaryOpNode *node = new unaryOpNode();
        node->op = current.value;
        match(OP_ARITH, "-");
        node->expression = parseUnary();
        return node;
    } else {
        return parsePrimary();
    }
}

Node *Parser::parsePrimary() {
    if (current.type == INT_LIT) {
        literalNode *node = new literalNode();
        node->value = current.value;
        node->type = current.type;
        match(INT_LIT, "int_lit");
        return node;
    } else if (current.type == FLOAT_LIT) {
        literalNode *node = new literalNode();
        node->value = current.value;
        node->type = current.type;
        match(FLOAT_LIT, "float_lit");
        return node;
    } else if (current.type == STRING_LIT) {
        literalNode *node = new literalNode();
        node->value = current.value;
        node->type = current.type;
        match(STRING_LIT, "string_lit");
        return node;
    } else if (current.type == RESERVED && current.value == "true") {
        literalNode *node = new literalNode();
        node->value = current.value;
        node->type = current.type;
        match(RESERVED, "true");
        return node;
    } else if (current.type == RESERVED && current.value == "false") {
        literalNode *node = new literalNode();
        node->value = current.value;
        node->type = current.type;
        match(RESERVED, "false");
        return node;
    } else if (current.type == ID) {
        identifierNode *node = new identifierNode();
        node->name = current.value;
        match(ID, "id");
        return node;
    } else if (current.type == SYMBOLS && current.value == "(") {
        match(SYMBOLS, "(");
        Node *node = parseExpr();
        match(SYMBOLS, ")");
        return node;
    } else {
        error("Expected a statement.", "Syntax", current.line, current.col);
        return nullptr;
    }
}

programNode *Parser::parse() { return parseProgram(); }

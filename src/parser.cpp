#include "error.h"
#include "parser.h"

Parser::Parser(const std::string& source) : lexer(source) { current = lexer.nextToken(); };

void Parser::match(TokenType expected, std::string label)
{
    bool typeMatch = current.type == expected;
    bool valueMatch = (expected == SYMBOLS || expected == RESERVED) ? current.value == label : true;

    if(typeMatch && valueMatch)
    {
        current = lexer.nextToken();
    }
    else
    {
        error("Expected: " + label + ", got: " + (current.type == END ? "end of file" : current.value), "Syntax", current.line, current.col);
    }
}

void Parser::parseProgram()
{
    parseItemList();
    if (current.type != END)
    {
        error("Expected end of file, got: " + current.value, "Syntax", current.line, current.col);
    }
}

void Parser::parseItemList()
{
    if (current.type == END || (current.type == SYMBOLS && current.value == "}")) return;

    parseItem();
    parseItemList();
}

void Parser::parseItem()
{
    if (current.type == RESERVED && current.value == "var") parseDeclaration();
    else parseStatement();
}

void Parser::parseDeclaration()
{
    match(RESERVED, "var");
    parseType();
    match(ID, "id");
    match(SYMBOLS, "=");
    parseExpr();
    match(SYMBOLS, ";");
}

void Parser::parseType()
{
    if (current.type == RESERVED &&
    (current.value == "int" || current.value == "float" || current.value == "bool" || current.value == "string"))
    {
        match(RESERVED, current.value);
    }
    else
    {
        error("Expected a type, got: " + current.value, "Syntax", current.line, current.col);
    }
}

void Parser::parseStatement()
{
    if (current.type == ID)
    {
        parseAssign();
        match(SYMBOLS, ";");
    }
    else if (current.type == RESERVED && current.value == "print")
    {
        parsePrint();
        match(SYMBOLS, ";");
    }
    else if (current.type == RESERVED && current.value == "if") parseIfStmt();
    else if (current.type == RESERVED && current.value == "while") parseWhileStmt();
    else if (current.type == SYMBOLS && current.value == "{") parseBlock();
    else error("Expected a statement, got: " + current.value, "Syntax", current.line, current.col);
}

void Parser::parseBlock()
{
    match(SYMBOLS, "{");
    parseItemList();
    match(SYMBOLS, "}");
}

void Parser::parseAssign()
{
    match(ID, "id");
    match(SYMBOLS, "=");
    parseExpr();
}

void Parser::parsePrint()
{
    match(RESERVED, "print");
    match(SYMBOLS, "(");
    parseExpr();
    match(SYMBOLS, ")");
}

void Parser::parseIfStmt()
{
    match(RESERVED, "if");
    match(SYMBOLS, "(");
    parseExpr();
    match(SYMBOLS, ")");
    parseBlock();
    parseElsePart();
}

void Parser::parseElsePart()
{
    if (current.type == RESERVED && current.value == "else")
    {
        match(RESERVED, "else");
        parseBlock();
    }
}

void Parser::parseWhileStmt()
{
    match(RESERVED, "while");
    match(SYMBOLS, "(");
    parseExpr();
    match(SYMBOLS, ")");
    parseBlock();
}

void Parser::parseExpr()
{
    parseLogicOR();
}

void Parser::parseLogicOR()
{
    parseLogicAND();

    while (current.type == OP_LOGIC && current.value == "||")
    {
        match(OP_LOGIC, "||");
        parseLogicAND();
    }
}

void Parser::parseLogicAND()
{
    parseEquality();

    while (current.type == OP_LOGIC && current.value == "&&")
    {
        match(OP_LOGIC, "&&");
        parseEquality();
    }
}

void Parser::parseEquality()
{
    parseRelation();

    if (current.type == OP_RELATE && (current.value == "==" || current.value == "!="))
    {
        match(OP_RELATE, current.value);
        parseRelation();
    }
}

void Parser::parseRelation()
{
    parseTerm();

    if (current.type == OP_RELATE &&
    (current.value == "<" || current.value == "<=" || current.value == ">" || current.value == ">="))
    {
        match(OP_RELATE, current.value);
        parseTerm();
    }
}

void Parser::parseTerm()
{
    parseFactor();

    while (current.type == OP_ARITH && (current.value == "+" || current.value == "-"))
    {
        match(OP_ARITH, current.value);
        parseFactor();
    }
}

void Parser::parseFactor()
{
    parseUnary();

    while (current.type == OP_ARITH && (current.value == "*" || current.value == "/"))
    {
        match(OP_ARITH, current.value);
        parseUnary();
    }
}

void Parser::parseUnary()
{
    if (current.type == OP_LOGIC && current.value == "!")
    {
        match(OP_LOGIC, "!");
        parseUnary();
    }
    else if (current.type == OP_ARITH && current.value == "-")
    {
        match(OP_ARITH, "-");
        parseUnary();
    }
    else
    {
        parsePrimary();
    }
}

void Parser::parsePrimary()
{
    if (current.type == INT_LIT) match(INT_LIT, "int_lit");
    else if (current.type == FLOAT_LIT) match(FLOAT_LIT, "float_lit");
    else if (current.type == STRING_LIT) match(STRING_LIT, "string_lit");
    else if (current.type == RESERVED && current.value == "true") match(RESERVED, "true");
    else if (current.type == RESERVED && current.value == "false") match(RESERVED, "false");
    else if (current.type == ID) match(ID, "id");
    else if (current.type == SYMBOLS && current.value == "(")
    {
        match(SYMBOLS, "(");
        parseExpr();
        match(SYMBOLS, ")");
    }
    else error("Expected a statement.", "Syntax", current.line, current.col);
}

void Parser::parse()
{
    parseProgram();
}
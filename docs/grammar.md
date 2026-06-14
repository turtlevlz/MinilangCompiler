# Tokens

Type | Description |
-----|-------------|
RESERVED | Includes reserved words like: var, if, else, etc |
ID | Variable identifiers |
INT_LIT | Literal Integers |
FLOAT_LIT | Literal Floats |
STRING_LIT | Literal Strings |
OP_ARITH | Arithmetic operators: +, -, *, / |
OP_RELATE | Relational operators: <, <=, >=, >, ==, != |
OP_LOGIC | Logical operators: &&, ||, ! |
SYMBOLS | Symbols: (), {}, ;, = |
UNKNOWN | Unknown characters. Will call `error()` and exit. |
END | End of File |

# Grammar

```
program    -> item_list EOF ;
item_list  -> item item_list | epsilon ;
item       -> decl | stmt ;
decl       -> "var" type ID ";" ;
type       -> "int" | "float" | "bool" | "string" ;
stmt       -> assign ";"
            | print ";"
            | if_stmt
            | while_stmt
            | block ;
block      -> "{" item_list "}" ;
assign     -> ID "=" expr ;
print      -> "print" "(" expr ")" ;
if_stmt    -> "if" "(" expr ")" block else_part ;
else_part  -> "else" block | epsilon ;
while_stmt -> "while" "(" expr ")" block ;
expr       -> logic_or ;
logic_or   -> logic_and ("||" logic_and)* ;
logic_and  -> equality ("&&" equality)* ;
equality   -> relation (("==" | "!=") relation)? ;
relation   -> term (("<" | "<=" | ">" | ">=") term)? ;
term       -> factor (("+" | "-") factor)* ;
factor     -> unary (("*" | "/") unary)* ;
unary      -> ("!" | "-") unary | primary ;
primary    -> INT_LIT
            | FLOAT_LIT
            | STRING_LIT
            | "true"
            | "false"
            | ID
            | "(" expr ")" ; 
```

# LL(1) Table

Non-Terminal | var | int/float/bool/string | ID | print | if | while | { | } / EOF | ! / - / literals / true / false / ( | else | ;
-------------|-----|-----------------------|----|-------|----|----|---|-------|--------------------------------------|------|---
program | item_list EOF | | item_list EOF | item_list EOF | item_list EOF | item_list EOF | item_list EOF | item_list EOF | item_list EOF | |
item_list | item item_list | | item item_list | item item_list | item item_list | item item_list | item item_list | epsilon | item item_list | |
item | decl | | stmt | stmt | stmt | stmt | stmt | | stmt | |
decl | var type ID ; | | | | | | | | | |
type | | -> matched keyword | | | | | | | | |
stmt | | | assign ; | print ; | if_stmt | while_stmt | block | | expr-based stmt | |
block | | | | | | | { item_list } | | | |
assign | | | ID = expr | | | | | | | |
print | | | | print ( expr ) | | | | | | |
if_stmt | | | | | if ( expr ) block else_part | | | | | |
else_part | | | | | | | | epsilon | | else block |
while_stmt | | | | | | while ( expr ) block | | | | |
expr | | | logic_or | | | | | | logic_or | |
logic_or | | | logic_and (|| logic_and)* | | | | | | logic_and (|| logic_and)* | |
logic_and | | | equality (&& equality)* | | | | | | equality (&& equality)* | |
equality | | | relation ((==|!=) relation)? | | | | | | relation ((==|!=) relation)? | |
relation | | | term ((<|<=|>|>=) term)? | | | | | | term ((<|<=|>|>=) term)? | |
term | | | factor ((+|-) factor)* | | | | | | factor ((+|-) factor)* | |
factor | | | unary ((*|/) unary)* | | | | | | unary ((*|/) unary)* | |
unary | | | primary | | | | | | !/- unary or primary | |
primary | | | ID | | | | | | INT_LIT / FLOAT_LIT / STRING_LIT / true / false / ( expr ) | |

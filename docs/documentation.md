# Compiler documentation
Documentation for each component and their functions.

# Lexer
Lexer class takes a source string, and stores line and column for error handling.
`lexer.h` contains multiple unordered sets that store reserved words, arithmetical, relational, and logical operators, and symbols.

Function | Description |
---------|-------------|
`next()` | Advances through the file, adds +1 line if current character is `\n`, otherwise adds +1 to column count |
`epsilon()` | Advances through the file until the current character is not a blank space |
`create(type, value)` | Returns a Token with type, value and the current line and column |
`readWord()` | Reads and creates a token of type `RESERVED` or `ID` depending on if the word read is in RESERVED_WORDS |
`readNum()` | Reads and creates a token of type `INT_LIT` or `FLOAT_LIT` depending on if the number has a decimal point |
`readStr()` | Reads and creates a token of type `STR_LIT`, unless the string is unclosed, then it calls the error function |
`readOp()` | Reads and creates an operator token. What type of operator token is created depends on if the operator is found in one of the unordered sets |
`readSym()` | Reads and creates a token of type symbol, and validates it by searching for the symbol in the unordered set |
`nextToken()` | Reads the current character and matches it to which read function it would call. For example, if the character being read is alphanumeric or _, it calls `readWord()` |
`tokenize()` | Advances through the file and calls `nextToken()` until it finds a token of type `END`. Returns a vector of tokens. |

# Parser and AST
Parser class takes a source string, and initializes a Lexer and a current Token. Each parse function in the parser returns a Node to create the AST.

The AST has a base `Node` class, from which every other node inherits.

## AST Nodes
Node | Description |
-----|-------------|
`Node` | Base node class. Every other node inherits this |
`programNode` | Root of the AST. Contains a vector of nodes. |
`declNode` | Declaration node, has a type and a name. |
`assignNode` | Assign node, has a name and a child node. |
`printNode` | Print statement node, has a child node. |
`ifNode` | If statement node, has three child nodes, one for condition, one for then blocks, and one for else blocks. |
`whileNode` | While loop node, has two child nodes, one for condition, and one for the body of the loop. |
`blockNode` | Block node, has a vector of nodes. |
`binaryOpNode` | Binary Operation node, has an operator, and two child nodes. |
`unaryOpNode` | Unary Operation node, has an operator, and a child node. |
`literalNode` | Literal node, has a value, and a type. |
`identifierNode` | Identifier node, has a name. |

## Parser
Function | Description |
---------|-------------|
`match(expected, label)` | Takes an expected TokenType and a label. If both match with what the parser expects, (label is only needed to match if it receives type `SYMBOLS` or `RESERVED`) then advances to the next token, else it calls the error function. |
`parseProgram()` | Calls parseItemList(items), expects an `END` token after parsing. Returns AST. | 
`parseItemList(items)` | Receives a vector of Nodes and pushes to that vector what is returned from `parseItem()`, calls itself recursively with the new value of `items`. Returns if it finds a token of type `END` or `SYMBOLS` and is `}`. Does not return a node. |
`parseItem()` | Parses a declaration if current token type is `RESERVED` and its value is `var`. Otherwise calls `parseStatement`. |
`parseDeclaration()` | Matches the type and value of the current token with `RESERVED` and `var`. Parses a type, and matches `ID`, followed by a match for `SYMBOLS, ;`. |
`parseType()` | Matches `RESERVED` and reserved words for types. If type is not reserved or value is not a type, calls error function. Does not return a node. |
`parseStatement()` | Matches, and creates a Node depending on what is received. Valid statements include assignments e.g: `x = 10`, printing `print(x)`, if statements `if (x)`, while statements `while (x)`, and blocks `{ ... }`. |
`parseBlock()` | Matches opening brackets `{`, followed by a call to `parseItemList(statements)`, where the vector statements is a vector of Nodes stored in blockNode. Matches closing brackets `}`, and returns the resulting blockNode. |
`parseAssign()` | Matches `ID` and `SYMBOLS, =`, assignNode's child node is set to what is returned from `parseExpr()` |
`parsePrint()` | Matches `RESERVED, print` and `SYMBOLS, (`. Assigns the printNode's child node to what is returned from `parseExpr()` |
`parseIfStmt()` | Matches `RESERVED, if` and `SYMBOLS, (` assigns the condition node to what is returned from `parseExpr()`. Matches `SYMBOLS, )`, and assigns thenBlock to what is returned from `parseBlock()` and elseBlock to what is returned from `parseElsePart()` |
`parseElsePart()` | First checks if the current type and value is `RESERVED, else`, then matches and returns a call to `parseBlock`. If no else part is found, returns `nullptr` |
`parseWhileStmt()` | Matches `RESERVED, while` and `SYMBOLS, (`, assigns the condition node to what is returned from `parseExpr()`. Matches `SYMBOLS, )` and assigns the body node to what is returned from `parseBlock()` |
`parseExpr()` | Returns `parseLogicOR()` |
`parseLogicOR(), parseLogicAND(), parseTerm(), parseFactor()` | Creates a node that calls `parseLogicAND(), parseEquality(), parseFactor(), parseUnary()` respectively. If one of these functions finds its related operator, creates a `binaryOpNode` that assigns the current node as its left child, and assigns the right child as the respective function called. The function does this as long as the current type and value is it's respective symbol, e.g `parseLogicAND()` with `SYMBOLS, &&`. Corresponds to the * in the grammar rule, stating that zero or more occurrences are allowed. |
`parseEquality(), parseRelation()` | Similarly to the above, will create a node that calls `parseRelation() and parseTerm()` respectively and creates a `binaryOpNode`. However, these functions will only check once instead of doing so until the current type and value stops matching the expected operator. Corresponds to the ? in the grammar rule, stating that at most one occurrence is allowed. |
`parseUnary()` | Will check for not and negation statements, e.g. `!x`, and will create a `unaryOpNode` with its value being the current operator, and the expression being a recursive call to `parseUnary()`, if no negation statements are found, calls `parsePrimary()` |
`parsePrimary()` | Will return a literal node if it finds `INT_LIT, FLOAT_LIT, STRING_LIT`, `true or false`. If it finds `ID` will return an identifier node. If it finds `(` will match the opening parenthesis, call `parseExpr()`, match the closing parenthesis, and return the resulting node. Otherwise will call error function |
`parse()` | Parser's only public function. Calls `parseProgram()` and returns a `programNode`.|

# IR
The IR generates three-address-code (TAC). A TAC instruction consists of a type, a destination, and two sources. The IR has a vector of instructions.

Function | Description |
---------|-------------|
`newTemp(), newLabel()` | Generates a temporary value or a label. |
`generateProgram(programNode)` | Calls `generateItem(node)` for every node in a `programNode` items vector. | 
`generateItem(node)` | Calls `generateDecl(), generateAssign(), generatePrint(), generateIf(), generateWhile(), or generateBlock()` depending on the type of node received. |
`generateDecl(node)` | Adds an instruction of type `INS_DECL` to `instructions`. |
`generateAssign(node)` | Adds an instruction of type `INS_COPY` to `instructions`. |
`generatePrint(node)` | Adds an instruction of type `INS_PRINT` to `instructions`. |
`generateIf(node)` | Creates two new labels. Adds instruction of type `INS_IF_FALSE_GOTO`, with `source1` being the condition of the if statement. Generates instructions for every node in `thenBlock`. Adds two instructions, one of type `INS_GOTO`, the other of type `INS_LABEL`. Checks for an else statement, if found will generate instructions for every node in `elseBlock`. Finally, generates an instruction of type `INS_LABEL`. |
`generateWhile(node)` | Creates two new labels. Adds instructions of type `INS_LABEL` and `INS_IF_FALSE_GOTO`. Generates instructions for every node in `bodyBlock`. Then creates two more instructions, one of type `INS_GOTO` and one of type `INS_LABEL` |
`generateBlock()` | Calls `generateItem(node)` for every node in a `blockNode` statements vector. |
`generateExpr()` | Generates an instruction if the node received is either a `binaryOpNode` or a `unaryOpNode`; otherwise will return the `value` or `name` if the node received is a literal node or identifier node respectively |
`generate()` | Generates a vector of instructions. Calls `generateProgram(root)`. |

# Main
The main file of this compiler receives two arguments at most, a file, and an option. Options allowed for the compiler are:
```
--lexer     Lex the input, prints tokens.
--parser    Lex and parse the input, prints the AST.
--ir        Lex, parse, and generate Three-Address-Code. Prints TAC.
```

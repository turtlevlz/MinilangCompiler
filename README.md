# MiniLang Compiler

A MiniLang Compiler implemented in C++.

## Requirements:
```
g++.
make.
C++17 or newer.
```

## Documentation

Documentation on specific components such as the Lexer and Parser can be found in `docs/documentation.md`. Grammar for this MiniLang can be found in `grammar.md`.

## Running

To run this compiler, run the following in your terminal:

```shell
make all
./compiler [file]
```

This compiler supports multiple options:
```
--lexer Lex the input, prints tokens.
--parser Lex and parse the input, prints the AST.
--ir Lex, parse, and generate Three-Address-Code. Prints TAC.
```
Default behavior is pretty printing TAC.

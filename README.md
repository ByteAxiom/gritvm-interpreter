# GritVM Interpreter

A group C++ course project that interprets a small assembly-like language using custom vector and doubly linked-list data structures.

## Project context

This is a cleaned-up archival version of a college group project, presented as a portfolio artifact rather than active production software. Original contributor credits remain in the source and course materials.

## Run the tests

```bash
g++ -std=c++17 -Wall -Wextra -pedantic GritVM.cpp GritVMBase.cpp PP2Test.cpp -o gritvm-tests
./gritvm-tests
```

The included `.gvm` files provide example programs for arithmetic, sequences, surface area, and Towers of Hanoi.

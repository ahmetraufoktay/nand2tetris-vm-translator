# VM Translator (Project 7 & 8)

A C-based translator that converts **Nand2Tetris** Virtual Machine (VM) code into **Hack Assembly** language.

### Features (Project 7)
* **Memory Management:** Supports all segments (`local`, `argument`, `this`, `that`, `constant`, `static`, `temp`, `pointer`).
* **Stack Arithmetic:** Handles arithmetic (`add`, `sub`, `neg`), logical (`and`, `or`, `not`), and comparison (`eq`, `gt`, `lt`) commands.
* **Robust Parsing:** Cleans comments and whitespaces for accurate translation.

### To Be Done (Project 8)
* **Program Flow:** Support for `label`, `goto`, and `if-goto` commands.
* **Function Calls:** Support for `function`, `call`, and `return` commands.
* **Bootstrap Code:** Implementation of the initialization code that sets up the stack and calls `Sys.init`.

### How to Run
Provide the `.vm` file as an argument to the run script:

```bash
./run.sh test.vm

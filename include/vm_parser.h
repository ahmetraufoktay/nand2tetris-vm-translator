#ifndef VM_PARSER_H
#define VM_PARSER_H

typedef enum {
    C_PUSH,
    C_POP,
    C_LABEL,
    C_GOTO,
    C_IF,
    C_FUNCTION,
    C_CALL,
    C_RETURN,
    C_ARITHMETIC,
    C_UNKNOWN
} C_TYPE;

void parser_init(const char *fileName);

int parser_hasMoreLines();
int parser_advance();

C_TYPE parser_commandType();

char *parser_arg1();
int parser_arg2();

#endif

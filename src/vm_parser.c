#include "vm_parser.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static FILE *fp;
static char currentline[128];

void parser_init(const char *fileName) {
    fp = fopen(fileName, "r");

    if (fp == NULL) {
        perror("fopen");
        exit(1);
    }
}

int parser_hasMoreLines() { return !feof(fp); }

int parser_advance() {
    char *p, *comment, *end;

    while (fgets(currentline, sizeof(currentline), fp) != NULL) {

        comment = strstr(currentline, "//");
        if (comment)
            *comment = '\0';

        p = currentline;
        while (isspace((unsigned char)*p))
            p++;

        if (*p == '\0')
            continue;

        memmove(currentline, p, strlen(p) + 1);

        end = currentline + strlen(currentline) - 1;
        while (end >= currentline && isspace((unsigned char)*end)) {
            *end = '\0';
            end--;
        }

        return 1;
    }

    return 0;
}

C_TYPE parser_commandType() {
    char cmd[16];

    if (sscanf(currentline, "%15s", cmd) != 1)
        return C_UNKNOWN;

    if (strcmp(cmd, "push") == 0)
        return C_PUSH;

    if (strcmp(cmd, "pop") == 0)
        return C_POP;

    if (strcmp(cmd, "label") == 0)
        return C_LABEL;

    if (strcmp(cmd, "goto") == 0)
        return C_GOTO;

    if (strcmp(cmd, "if-goto") == 0)
        return C_IF;

    if (strcmp(cmd, "function") == 0)
        return C_FUNCTION;

    if (strcmp(cmd, "call") == 0)
        return C_CALL;

    if (strcmp(cmd, "return") == 0)
        return C_RETURN;

    if (strcmp(cmd, "add") == 0 || strcmp(cmd, "sub") == 0 ||
        strcmp(cmd, "neg") == 0 || strcmp(cmd, "eq") == 0 ||
        strcmp(cmd, "gt") == 0 || strcmp(cmd, "lt") == 0 ||
        strcmp(cmd, "and") == 0 || strcmp(cmd, "or") == 0 ||
        strcmp(cmd, "not") == 0)
        return C_ARITHMETIC;

    return C_UNKNOWN;
}

char *parser_arg1() {
    static char cmd[16];
    static char arg1[32];
    C_TYPE type;

    if (sscanf(currentline, "%15s", cmd) != 1)
        return "";

    type = parser_commandType();

    if (type == C_ARITHMETIC) {
        strcpy(arg1, cmd);
        return arg1;
    }

    if (type == C_RETURN)
        return "";

    if (sscanf(currentline, "%*s %31s", arg1) == 1)
        return arg1;

    return "";
}

int parser_arg2() {
    char cmd[16];

    int arg2;
    C_TYPE type;

    type = parser_commandType();

    if (type == C_PUSH || type == C_POP || type == C_FUNCTION ||
        type == C_CALL) {

        if (sscanf(currentline, "%*s %*s %d", &arg2) == 1)
            return arg2;
    }

    return -1;
}

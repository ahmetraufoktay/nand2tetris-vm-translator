#include "vm_codewriter.h"
#include "vm_parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static FILE *fp;
static char current_filename[64];

void codewriter_setFileName(const char *fileName) {
    strcpy(current_filename, fileName);
}

void codewriter_init(const char *fileName) {
    fp = fopen(fileName, "w");

    if (fp == NULL) {
        perror("fopen");
        exit(1);
    }
}

static void codewriter_writeComparison(const char *jump) {
    static int label_count = 0;

    fprintf(fp, "\
@SP\n\
AM=M-1\n\
D=M\n\
A=A-1\n\
D=M-D\n\
@TRUE_%d\n\
D;%s\n\
@SP\n\
A=M-1\n\
M=0\n\
@CONTINUE_%d\n\
0;JMP\n\
(TRUE_%d)\n\
@SP\n\
A=M-1\n\
M=-1\n\
(CONTINUE_%d)\n",
            label_count, jump, label_count, label_count, label_count);

    label_count++;
};

void codewriter_writeArithmetic(const char *command) {
    if (strcmp(command, "add") == 0) {
        fprintf(fp, "\
@SP\n\
AM=M-1\n\
D=M\n\
A=A-1\n\
M=D+M\n");
    } else if (strcmp(command, "sub") == 0) {
        fprintf(fp, "\
@SP\n\
AM=M-1\n\
D=M\n\
A=A-1\n\
M=M-D\n");
    } else if (strcmp(command, "neg") == 0) {
        fprintf(fp, "\
@SP\n\
A=M-1\n\
M=-M\n");
    } else if (strcmp(command, "eq") == 0) {
        codewriter_writeComparison("JEQ");
    } else if (strcmp(command, "gt") == 0) {
        codewriter_writeComparison("JGT");
    } else if (strcmp(command, "lt") == 0) {
        codewriter_writeComparison("JLT");
    } else if (strcmp(command, "and") == 0) {
        fprintf(fp, "\
@SP\n\
AM=M-1\n\
D=M\n\
A=A-1\n\
M=D&M\n");
    } else if (strcmp(command, "or") == 0) {
        fprintf(fp, "\
@SP\n\
AM=M-1\n\
D=M\n\
A=A-1\n\
M=D|M\n");
    } else if (strcmp(command, "not") == 0) {
        fprintf(fp, "\
@SP\n\
A=M-1\n\
M=!M\n");
    }
}

void codewriter_writePushPop(C_TYPE command, const char *segment, int index) {
    if (command == C_PUSH) {
        if (strcmp(segment, "constant") == 0) {
            fprintf(fp, "\
@%d\n\
D=A\n\
@SP\n\
A=M\n\
M=D\n\
@SP\n\
M=M+1\n",
                    index);
        } else if (strcmp(segment, "local") == 0) {
            fprintf(fp, "\
@LCL\n\
D=M\n\
@%d\n\
D=D+A\n\
A=D\n\
D=M\n\
@SP\n\
A=M\n\
M=D\n\
@SP\n\
M=M+1\n",
                    index);
        } else if (strcmp(segment, "argument") == 0) {
            fprintf(fp, "\
@ARG\n\
D=M\n\
@%d\n\
D=D+A\n\
A=D\n\
D=M\n\
@SP\n\
A=M\n\
M=D\n\
@SP\n\
M=M+1\n",
                    index);
        } else if (strcmp(segment, "this") == 0) {
            fprintf(fp, "\
@THIS\n\
D=M\n\
@%d\n\
D=D+A\n\
A=D\n\
D=M\n\
@SP\n\
A=M\n\
M=D\n\
@SP\n\
M=M+1\n",
                    index);
        } else if (strcmp(segment, "that") == 0) {
            fprintf(fp, "\
@THAT\n\
D=M\n\
@%d\n\
D=D+A\n\
A=D\n\
D=M\n\
@SP\n\
A=M\n\
M=D\n\
@SP\n\
M=M+1\n",
                    index);
        } else if (strcmp(segment, "static") == 0) {
            fprintf(fp, "\
@%s.%d\n\
D=M\n\
@SP\n\
A=M\n\
M=D\n\
@SP\n\
M=M+1\n",
                    current_filename, index);
        } else if (strcmp(segment, "temp") == 0) {
            fprintf(fp, "\
@%d\n\
D=A\n\
@5\n\
A=D+A\n\
D=M\n\
@SP\n\
A=M\n\
M=D\n\
@SP\n\
M=M+1\n",
                    index);
        } else if (strcmp(segment, "pointer") == 0) {
            fprintf(fp, "\
@%d\n\
D=M\n\
@SP\n\
A=M\n\
M=D\n\
@SP\n\
M=M+1\n",
                    index + 3);
        }
    } else if (command == C_POP) {
        if (strcmp(segment, "local") == 0) {
            fprintf(fp, "\
@LCL\n\
D=M\n\
@%d\n\
D=D+A\n\
@R13\n\
M=D\n\
@SP\n\
AM=M-1\n\
D=M\n\
@R13\n\
A=M\n\
M=D\n",
                    index);
        } else if (strcmp(segment, "argument") == 0) {
            fprintf(fp, "\
@ARG\n\
D=M\n\
@%d\n\
D=D+A\n\
@R13\n\
M=D\n\
@SP\n\
AM=M-1\n\
D=M\n\
@R13\n\
A=M\n\
M=D\n",
                    index);
        } else if (strcmp(segment, "this") == 0) {
            fprintf(fp, "\
@THIS\n\
D=M\n\
@%d\n\
D=D+A\n\
@R13\n\
M=D\n\
@SP\n\
AM=M-1\n\
D=M\n\
@R13\n\
A=M\n\
M=D\n",
                    index);
        } else if (strcmp(segment, "that") == 0) {
            fprintf(fp, "\
@THAT\n\
D=M\n\
@%d\n\
D=D+A\n\
@R13\n\
M=D\n\
@SP\n\
AM=M-1\n\
D=M\n\
@R13\n\
A=M\n\
M=D\n",
                    index);
        } else if (strcmp(segment, "static") == 0) {
            fprintf(fp, "\
@SP\n\
AM=M-1\n\
D=M\n\
@%s.%d\n\
M=D\n",
                    current_filename, index);
        } else if (strcmp(segment, "temp") == 0) {
            fprintf(fp, "\
@%d\n\
D=A\n\
@5\n\
D=D+A\n\
@R13\n\
M=D\n\
@SP\n\
AM=M-1\n\
D=M\n\
@R13\n\
A=M\n\
M=D\n",
                    index);
        } else if (strcmp(segment, "pointer") == 0) {
            fprintf(fp, "\
@SP\n\
AM=M-1\n\
D=M\n\
@%d\n\
M=D\n",
                    index + 3);
        }
    }
}

void codewriter_close() { fclose(fp); }

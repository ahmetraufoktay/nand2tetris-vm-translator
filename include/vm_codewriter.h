#ifndef VM_CODEWRITER_H
#define VM_CODEWRITER_H

#include "vm_parser.h"
void codewriter_init(const char *fileName);

void codewriter_setFileName(const char *fileName);
void codewriter_writeArithmetic(const char *command);
void codewriter_writePushPop(C_TYPE command, const char *segment, int index);

void codewriter_close();

#endif

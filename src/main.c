#include "vm_codewriter.h"
#include "vm_parser.h"
#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[]) {
    char vm_file[128];
    char asm_file[128];
    char *dot;
    C_TYPE type;

    if (argc < 2) {
        printf("Kullanim: %s <dosya_adi.vm>\n", argv[0]);
        return 1;
    }

    strcpy(vm_file, argv[1]);

    dot = strrchr(vm_file, '.');
    if (dot)
        *dot = '\0';

    sprintf(asm_file, "%s.asm", vm_file);

    parser_init(argv[1]);
    codewriter_init(asm_file);
    codewriter_setFileName(vm_file);

    // DOĞRU DÖNGÜ: advance 0 dönerse (dosya bittiyse) döngü durur
    while (parser_advance()) {
        type = parser_commandType();

        if (type == C_ARITHMETIC) {
            codewriter_writeArithmetic(parser_arg1());
        } else if (type == C_PUSH || type == C_POP) {
            codewriter_writePushPop(type, parser_arg1(), parser_arg2());
        }
    }

    codewriter_close();
    printf("Ceviri tamamlandi: %s\n", asm_file);

    return 0;
}

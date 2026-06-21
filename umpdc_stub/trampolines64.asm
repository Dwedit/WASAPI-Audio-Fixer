PTR_SIZE TEXTEQU %8
REGA     TEXTEQU <rax>
REGD     TEXTEQU <rdx>

EXTERN original_funcs:QWORD

INCLUDE trampolines.asm

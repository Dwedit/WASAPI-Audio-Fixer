.486
.MODEL flat, stdcall

PTR_SIZE TEXTEQU %4
REGA     TEXTEQU <eax>
REGD     TEXTEQU <edx>

EXTERN original_funcs:DWORD

INCLUDE trampolines.asm

default rel

%define MATRIX rcx              
%define OUTPUT rdx
%define ROWS   r8

section .rdata  align=4
meters_per_km:     dd 1000.0
seconds_per_hour:  dd 3600.0

section .text
global compute_acceleration

compute_acceleration:
    test    ROWS, ROWS
    jz      .done

    movss   xmm1, [meters_per_km]
    movss   xmm2, [seconds_per_hour]

.next_row:
    movss   xmm0, [MATRIX + 4]      
    subss   xmm0, [MATRIX]         
    mulss   xmm0, xmm1             
    divss   xmm0, xmm2              
    divss   xmm0, [MATRIX + 8]     
    cvtss2si eax, xmm0              
    mov     [OUTPUT], eax

    add     MATRIX, 12              
    add     OUTPUT, 4              
    dec     ROWS
    jnz     .next_row

.done:
    ret

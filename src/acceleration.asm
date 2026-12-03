default rel

%define MATRIX rcx              ; Windows x64 calling convention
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
    movss   xmm0, [MATRIX + 4]      ; xmm0 = Vf (km/h)
    subss   xmm0, [MATRIX]          ; xmm0 = Vf - Vi (km/h)
    mulss   xmm0, xmm1              ; m/h
    divss   xmm0, xmm2              ; m/s
    divss   xmm0, [MATRIX + 8]      ; m/s^2
    cvtss2si eax, xmm0              ; float -> int, round to nearest
    mov     [OUTPUT], eax

    add     MATRIX, 12              ; next row (3 floats)
    add     OUTPUT, 4               ; next result
    dec     ROWS
    jnz     .next_row

.done:
    ret

; void compute_acceleration(const float *matrix, int *out, size_t rows);
;
; matrix : rows x 3 single floats, row-major {Vi (km/h), Vf (km/h), T (s)}
; out    : rows x 1 32-bit integers, acceleration in m/s^2
;
; acceleration = ((Vf - Vi) * 1000 / 3600) / T
; Uses only scalar SIMD (XMM) registers and scalar single-precision
; instructions. cvtss2si rounds to the nearest integer (default MXCSR).

default rel

%ifidn __OUTPUT_FORMAT__, win64
    %define MATRIX rcx          ; Windows x64 calling convention
    %define OUTPUT rdx
    %define ROWS   r8
%else
    %define MATRIX rdi          ; System V (Linux) calling convention
    %define OUTPUT rsi
    %define ROWS   rdx
%endif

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

%ifidn __OUTPUT_FORMAT__, elf64
section .note.GNU-stack noalloc noexec nowrite progbits
%endif

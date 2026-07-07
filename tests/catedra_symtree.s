# symtree.s — Árbol simétrico en RISC-V assembly
# Array en 0x1000: {6, 4, 4, 1, 2, 2, 1} (árbol nivel-a-nivel)
#           6
#          / \
#         4   4
#        /\ / \
#       1 2 2  1
# Resultado: a0 = 1 (es simétrico)

.globl _start
_start:
    lui  sp, 0x10            # sp = 0x10000

    # Inicializar array en 0x1000
    lui  a0, 0x1             # a0 = 0x1000
    addi t0, x0, 6;  sw t0,  0(a0)
    addi t0, x0, 4;  sw t0,  4(a0)
    addi t0, x0, 4;  sw t0,  8(a0)
    addi t0, x0, 1;  sw t0, 12(a0)
    addi t0, x0, 2;  sw t0, 16(a0)
    addi t0, x0, 2;  sw t0, 20(a0)
    addi t0, x0, 1;  sw t0, 24(a0)

    # is_symmetric(arr=0x1000, n=7)
    lui  a0, 0x1             # a0 = arr
    addi a1, x0, 7           # a1 = n
    jal  ra, is_symmetric
    # a0 = 1 si es simétrico

_end:
    j    _end                # infinite loop

# is_symmetric(a0=arr, a1=n) -> a0 = 1/0
is_symmetric:
    beq  a1, x0, _sym_empty  # if n==0 return 1
    addi sp, sp, -8
    sw   ra, 0(sp)
    sw   s0, 4(sp)
    mv   s0, a0              # s0 = arr
    # solve(arr, l=0, r=n-1)
    addi a1, x0, 0           # l = 0
    addi a2, a1, -1          # r = n-1 (a1 todavía es n)
    # Recalculo: r = n-1
    lw   t0, 0(sp)           # t0 no, uso a1 que es n
    # Tengo que recalcular. Guardo n en t0 antes de pisar a1.
    mv   t0, a1              # t0 = n
    addi a1, x0, 0           # l = 0
    addi a2, t0, -1          # r = n-1
    jal  ra, solve
    lw   ra, 0(sp)
    lw   s0, 4(sp)
    addi sp, sp, 8
    jalr x0, ra, 0
_sym_empty:
    addi a0, x0, 1
    jalr x0, ra, 0

# solve(a0=arr, a1=l, a2=r) -> a0=1/0
# Compara arr[l] == arr[r], luego recursivo con (2l+1,2r+2) y (2l+2,2r+1)
solve:
    # Base: l >= r → return 1 (índices que se cruzan o igualan)
    bge  a1, a2, _solve_base

    # Cargar arr[l] y arr[r]
    slli t0, a1, 2
    add  t0, a0, t0
    lw   t0, 0(t0)           # t0 = arr[l]
    slli t1, a2, 2
    add  t1, a0, t1
    lw   t1, 0(t1)           # t1 = arr[r]

    bne  t0, t1, _solve_fail # if arr[l] != arr[r] → return 0

    # Guardar registros
    addi sp, sp, -24
    sw   ra,  0(sp)
    sw   s0,  4(sp)
    sw   s1,  8(sp)
    sw   s2, 12(sp)
    sw   s3, 16(sp)
    sw   s4, 20(sp)

    mv   s0, a0              # s0 = arr
    mv   s1, a1              # s1 = l
    mv   s2, a2              # s2 = r

    # solve(arr, 2*l+1, 2*r+2)
    slli s3, s1, 1
    addi s3, s3, 1           # s3 = 2*l+1
    slli s4, s2, 1
    addi s4, s4, 2           # s4 = 2*r+2

    mv   a0, s0
    mv   a1, s3
    mv   a2, s4
    jal  ra, solve
    mv   t2, a0              # t2 = result1

    beq  t2, x0, _solve_cleanup_fail  # if first call fails, short-circuit

    # solve(arr, 2*l+2, 2*r+1)
    slli s3, s1, 1
    addi s3, s3, 2           # 2*l+2
    slli s4, s2, 1
    addi s4, s4, 1           # 2*r+1

    mv   a0, s0
    mv   a1, s3
    mv   a2, s4
    jal  ra, solve
    # a0 = result2

    lw   ra,  0(sp)
    lw   s0,  4(sp)
    lw   s1,  8(sp)
    lw   s2, 12(sp)
    lw   s3, 16(sp)
    lw   s4, 20(sp)
    addi sp, sp, 24
    jalr x0, ra, 0

_solve_cleanup_fail:
    lw   ra,  0(sp)
    lw   s0,  4(sp)
    lw   s1,  8(sp)
    lw   s2, 12(sp)
    lw   s3, 16(sp)
    lw   s4, 20(sp)
    addi sp, sp, 24
    addi a0, x0, 0
    jalr x0, ra, 0

_solve_base:
    addi a0, x0, 1
    jalr x0, ra, 0

_solve_fail:
    addi a0, x0, 0
    jalr x0, ra, 0

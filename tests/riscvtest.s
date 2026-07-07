# riscvtest.s — Test de instrucciones RV32I
# Convención: x28 (t3) = resultado, x29 (t4) = esperado
# Al final: x31 = 0 → todo OK, x31 > 0 → cantidad de errores

.section .text
.globl _start

_start:
    li   x30, 0           # x30 = error_count = 0

    # ─── ADD ───────────────────────────────────────────────────────────────
    li   x1,  10
    li   x2,  7
    add  x3,  x1, x2      # 10+7 = 17
    li   x29, 17
    beq  x3, x29, 1f
    addi x30, x30, 1
1:
    # ─── SUB ───────────────────────────────────────────────────────────────
    sub  x3, x1, x2       # 10-7 = 3
    li   x29, 3
    beq  x3, x29, 2f
    addi x30, x30, 1
2:
    # ─── AND, OR, XOR ──────────────────────────────────────────────────────
    and  x3, x1, x2       # 10&7 = 2
    li   x29, 2
    beq  x3, x29, 3f
    addi x30, x30, 1
3:
    or   x3, x1, x2       # 10|7 = 15
    li   x29, 15
    beq  x3, x29, 4f
    addi x30, x30, 1
4:
    xor  x3, x1, x2       # 10^7 = 13
    li   x29, 13
    beq  x3, x29, 5f
    addi x30, x30, 1
5:
    # ─── SLL, SRL, SRA ─────────────────────────────────────────────────────
    li   x1, 1
    li   x2, 4
    sll  x3, x1, x2       # 1<<4 = 16
    li   x29, 16
    beq  x3, x29, 6f
    addi x30, x30, 1
6:
    li   x1, 64
    srl  x3, x1, x2       # 64>>4 = 4
    li   x29, 4
    beq  x3, x29, 7f
    addi x30, x30, 1
7:
    sra  x3, x1, x2       # 64>>4 = 4 (positivo)
    beq  x3, x29, 8f
    addi x30, x30, 1
8:
    # ─── SLT, SLTU ─────────────────────────────────────────────────────────
    li   x1, 3
    li   x2, 10
    slt  x3, x1, x2       # 3<10 = 1
    li   x29, 1
    beq  x3, x29, 9f
    addi x30, x30, 1
9:
    slt  x3, x2, x1       # 10<3 = 0
    li   x29, 0
    beq  x3, x29, 10f
    addi x30, x30, 1
10:
    sltu x3, x1, x2       # 3<10 unsigned = 1
    li   x29, 1
    beq  x3, x29, 11f
    addi x30, x30, 1
11:
    # ─── ADDI, XORI, ANDI, ORI ─────────────────────────────────────────────
    addi x1, x0, 42
    li   x29, 42
    beq  x1, x29, 12f
    addi x30, x30, 1
12:
    addi x1, x0, 255
    xori x1, x1, 15       # 0xFF ^ 0x0F = 0xF0 = 240
    li   x29, 240
    beq  x1, x29, 13f
    addi x30, x30, 1
13:
    andi x1, x1, 0x0F     # 0xF0 & 0x0F = 0
    li   x29, 0
    beq  x1, x29, 14f
    addi x30, x30, 1
14:
    ori  x1, x1, 0xAA     # 0 | 0xAA = 0xAA = 170
    li   x29, 170
    beq  x1, x29, 15f
    addi x30, x30, 1
15:
    # ─── SLLI, SRLI, SRAI ──────────────────────────────────────────────────
    li   x1, 1
    slli x1, x1, 8        # 1<<8 = 256
    li   x29, 256
    beq  x1, x29, 16f
    addi x30, x30, 1
16:
    srli x1, x1, 4        # 256>>4 = 16
    li   x29, 16
    beq  x1, x29, 17f
    addi x30, x30, 1
17:
    # ─── SLTI, SLTIU ───────────────────────────────────────────────────────
    li   x1, 5
    slti  x3, x1, 10      # 5<10 = 1
    li   x29, 1
    beq  x3, x29, 18f
    addi x30, x30, 1
18:
    sltiu x3, x1, 3       # 5<3 unsigned = 0
    li   x29, 0
    beq  x3, x29, 19f
    addi x30, x30, 1
19:
    # ─── LUI, AUIPC ────────────────────────────────────────────────────────
    lui  x1, 0xABCDE      # x1 = 0xABCDE000
    srli x3, x1, 12       # x3 = 0xABCDE
    li   x29, 0xABCDE
    beq  x3, x29, 20f
    addi x30, x30, 1
20:
    auipc x1, 0           # x1 = PC
    beq   x1, x0, fail_auipc
    j     21f
fail_auipc:
    addi x30, x30, 1
21:
    # ─── Loads y Stores ─────────────────────────────────────────────────────
    # Usamos la dirección de 'data_area' definida al final
    la   x5, data_area

    li   x1, 0x12345678
    sw   x1, 0(x5)
    lw   x3, 0(x5)
    beq  x3, x1, 22f
    addi x30, x30, 1
22:
    li   x1, 0xAB
    sb   x1, 4(x5)
    lbu  x3, 4(x5)
    beq  x3, x1, 23f
    addi x30, x30, 1
23:
    lb   x3, 4(x5)        # 0xAB como signed = -85
    li   x29, -85
    beq  x3, x29, 24f
    addi x30, x30, 1
24:
    li   x1, 0x1234
    sh   x1, 8(x5)
    lhu  x3, 8(x5)
    beq  x3, x1, 25f
    addi x30, x30, 1
25:
    # ─── BEQ, BNE, BLT, BGE, BLTU, BGEU ───────────────────────────────────
    li   x1, 5
    li   x2, 5
    beq  x1, x2, 26f
    addi x30, x30, 1
26:
    li   x1, 3
    li   x2, 7
    bne  x1, x2, 27f
    addi x30, x30, 1
27:
    blt  x1, x2, 28f      # 3<7
    addi x30, x30, 1
28:
    bge  x2, x1, 29f      # 7>=3
    addi x30, x30, 1
29:
    # ─── JAL ───────────────────────────────────────────────────────────────
    # JAL salta a jal_target, guardando PC+4 en x1.
    # La instrucción en PC+4 (error setter) NO debe ejecutarse.
    jal  x1, jal_target
    addi x30, x30, 1      # NO debe ejecutarse
jal_target:

    # ─── JALR: call/ret simple ─────────────────────────────────────────────
    # JAL llama a una función, JALR hace el ret.
    jal  x1, my_func      # x1 = return addr
    j    after_jalr       # salta después del ret
my_func:
    jalr x0, x1, 0        # ret (salta a x1)
    addi x30, x30, 1      # NO debe ejecutarse
after_jalr:

    # ─── Resultado ─────────────────────────────────────────────────────────
    mv   x31, x30         # x31 = errores (0 = todo OK)
    ebreak

.section .bss
data_area:
    .space 64

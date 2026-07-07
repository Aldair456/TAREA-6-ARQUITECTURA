#!/usr/bin/env python3
"""
Genera binarios de prueba RV32I sin necesitar el toolchain.
"""
import struct, os

HERE = os.path.dirname(__file__)

def write_bin(name, words):
    path = os.path.join(HERE, name)
    with open(path, 'wb') as f:
        for w in words:
            f.write(struct.pack('<I', w & 0xFFFFFFFF))
    print(f"  {name}  ({len(words)*4} bytes, {len(words)} instrucciones)")

# ─── Codificadores ────────────────────────────────────────────────────────────

def R(f7, rs2, rs1, f3, rd, op):
    return (f7<<25)|(rs2<<20)|(rs1<<15)|(f3<<12)|(rd<<7)|op

def I(imm, rs1, f3, rd, op):
    return ((imm&0xFFF)<<20)|(rs1<<15)|(f3<<12)|(rd<<7)|op

def S(imm, rs2, rs1, f3, op):
    return (((imm>>5)&0x7F)<<25)|(rs2<<20)|(rs1<<15)|(f3<<12)|((imm&0x1F)<<7)|op

def B(imm, rs2, rs1, f3):
    i12=(imm>>12)&1; i11=(imm>>11)&1; i10_5=(imm>>5)&0x3F; i4_1=(imm>>1)&0xF
    return (i12<<31)|(i10_5<<25)|(rs2<<20)|(rs1<<15)|(f3<<12)|(i4_1<<8)|(i11<<7)|0x63

def U(imm, rd, op): return (imm&0xFFFFF000)|(rd<<7)|op

def J(imm, rd):
    i20=(imm>>20)&1; i19_12=(imm>>12)&0xFF; i11=(imm>>11)&1; i10_1=(imm>>1)&0x3FF
    return (i20<<31)|(i19_12<<12)|(i11<<20)|(i10_1<<21)|(rd<<7)|0x6F

# Pseudoinstrucciones
def ADDI(rd,rs1,imm): return I(imm,rs1,0,rd,0x13)
def ADD(rd,rs1,rs2):  return R(0,rs2,rs1,0,rd,0x33)
def SUB(rd,rs1,rs2):  return R(0x20,rs2,rs1,0,rd,0x33)
def AND(rd,rs1,rs2):  return R(0,rs2,rs1,7,rd,0x33)
def OR(rd,rs1,rs2):   return R(0,rs2,rs1,6,rd,0x33)
def XOR(rd,rs1,rs2):  return R(0,rs2,rs1,4,rd,0x33)
def SLL(rd,rs1,rs2):  return R(0,rs2,rs1,1,rd,0x33)
def SRL(rd,rs1,rs2):  return R(0,rs2,rs1,5,rd,0x33)
def SRA(rd,rs1,rs2):  return R(0x20,rs2,rs1,5,rd,0x33)
def SLT(rd,rs1,rs2):  return R(0,rs2,rs1,2,rd,0x33)
def SLTU(rd,rs1,rs2): return R(0,rs2,rs1,3,rd,0x33)
def SLLI(rd,rs1,sh):  return I(sh,rs1,1,rd,0x13)
def SRLI(rd,rs1,sh):  return I(sh,rs1,5,rd,0x13)
def SRAI(rd,rs1,sh):  return I(0x400|sh,rs1,5,rd,0x13)
def SLTI(rd,rs1,imm): return I(imm,rs1,2,rd,0x13)
def XORI(rd,rs1,imm): return I(imm,rs1,4,rd,0x13)
def ORI(rd,rs1,imm):  return I(imm,rs1,6,rd,0x13)
def ANDI(rd,rs1,imm): return I(imm,rs1,7,rd,0x13)
def LW(rd,rs1,imm):   return I(imm,rs1,2,rd,0x03)
def LH(rd,rs1,imm):   return I(imm,rs1,1,rd,0x03)
def LB(rd,rs1,imm):   return I(imm,rs1,0,rd,0x03)
def LBU(rd,rs1,imm):  return I(imm,rs1,4,rd,0x03)
def LHU(rd,rs1,imm):  return I(imm,rs1,5,rd,0x03)
def SW(rs2,rs1,imm):  return S(imm,rs2,rs1,2,0x23)
def SB(rs2,rs1,imm):  return S(imm,rs2,rs1,0,0x23)
def SH(rs2,rs1,imm):  return S(imm,rs2,rs1,1,0x23)
def BEQ(rs1,rs2,imm): return B(imm,rs2,rs1,0)
def BNE(rs1,rs2,imm): return B(imm,rs2,rs1,1)
def BLT(rs1,rs2,imm): return B(imm,rs2,rs1,4)
def BGE(rs1,rs2,imm): return B(imm,rs2,rs1,5)
def BLTU(rs1,rs2,imm):return B(imm,rs2,rs1,6)
def BGEU(rs1,rs2,imm):return B(imm,rs2,rs1,7)
def LUI(rd,imm):      return U(imm,rd,0x37)
def AUIPC(rd,imm):    return U(imm,rd,0x17)
def JAL(rd,imm):      return J(imm,rd)
def JALR(rd,rs1,imm): return I(imm,rs1,0,rd,0x67)
EBREAK = 0x00100073
NOP    = ADDI(0,0,0)

# ─── Helper de checks ─────────────────────────────────────────────────────────
# Convenio: x28=resultado, x29=esperado, x30=error_count
# check(p, rd, expected) → si rd!=expected: x30++
# Usa siempre offset +8 en BEQ (salta el ADDI de incremento)

def check(p, rd, expected):
    """Verifica rd == expected. Si falla, incrementa x30."""
    p += [ADDI(29, 0, expected)]   # x29 = expected
    p += [BEQ(rd, 29, 8)]          # si rd==x29, salta el error
    p += [ADDI(30, 30, 1)]         # x30++ (contador de errores)

# ═══════════════════════════════════════════════════════════════════════════════
# TEST 1: riscvtest — verifica todas las instrucciones básicas
# Resultado: x31 = número de tests que FALLARON (0 = todo OK)
# ═══════════════════════════════════════════════════════════════════════════════
def gen_riscvtest():
    p = []
    p += [ADDI(30, 0, 0)]    # x30 = error_count = 0

    # ── R-type ──
    p += [ADDI(1,0,10), ADDI(2,0,7)]
    p += [ADD(3,1,2)];   check(p, 3, 17)   # ADD:  10+7=17
    p += [SUB(3,1,2)];   check(p, 3, 3)    # SUB:  10-7=3
    p += [AND(3,1,2)];   check(p, 3, 2)    # AND:  10&7=2
    p += [OR(3,1,2)];    check(p, 3, 15)   # OR:   10|7=15
    p += [XOR(3,1,2)];   check(p, 3, 13)   # XOR:  10^7=13
    p += [ADDI(2,0,3)]
    p += [SLL(3,1,2)];   check(p, 3, 80)   # SLL:  10<<3=80
    p += [ADDI(1,0,80), ADDI(2,0,3)]
    p += [SRL(3,1,2)];   check(p, 3, 10)   # SRL:  80>>3=10
    p += [SRA(3,1,2)];   check(p, 3, 10)   # SRA:  80>>3=10 (positivo)
    p += [ADDI(1,0,3), ADDI(2,0,10)]
    p += [SLT(3,1,2)];   check(p, 3, 1)    # SLT:  3<10=1
    p += [SLT(3,2,1)];   check(p, 3, 0)    # SLT:  10<3=0
    p += [SLTU(3,1,2)];  check(p, 3, 1)    # SLTU: 3<10=1

    # ── I-type aritmética ──
    p += [ADDI(1,0,0)]
    p += [ADDI(1,1,42)];  check(p, 1, 42)  # ADDI: 0+42=42
    p += [ADDI(1,0,0xFF), XORI(1,1,0x0F)]; check(p, 1, 0xF0)  # XORI
    p += [ADDI(1,0,0xFF), ANDI(1,1,0x0F)]; check(p, 1, 0x0F)  # ANDI
    p += [ADDI(1,0,0xF0), ORI(1,1,0x0F)];  check(p, 1, 0xFF)  # ORI
    p += [ADDI(1,0,1),  SLLI(1,1,4)];      check(p, 1, 16)    # SLLI
    p += [ADDI(1,0,64), SRLI(1,1,3)];      check(p, 1, 8)     # SRLI
    p += [ADDI(1,0,10), SLTI(3,1,20)];     check(p, 3, 1)     # SLTI 10<20=1
    p += [ADDI(1,0,10), SLTI(3,1,5)];      check(p, 3, 0)     # SLTI 10<5=0

    # ── Memoria: usamos 0x80000 como área de datos ──
    p += [LUI(5, 0x80000)]
    p += [ADDI(1,0,0x7FF), SW(1,5,0), LW(3,5,0)];  check(p, 3, 0x7FF)   # SW/LW
    p += [ADDI(1,0,0xAB),  SB(1,5,8), LBU(3,5,8)]; check(p, 3, 0xAB)    # SB/LBU
    p += [ADDI(1,0,0x1FF), SH(1,5,12),LHU(3,5,12)];check(p, 3, 0x1FF)   # SH/LHU
    # LB sign-extend: guardar -1 (0xFF como byte), leer con LB → -1
    p += [ADDI(1,0,-1), SB(1,5,16), LB(3,5,16)]
    p += [ADDI(29,0,-1), BEQ(3,29,8), ADDI(30,30,1)]  # check LB sign-extend

    # ── Branches ──
    p += [ADDI(1,0,5), ADDI(2,0,5)]
    p += [BEQ(1,2,8), ADDI(30,30,1)]         # BEQ tomado: no incrementa
    p += [ADDI(1,0,3), ADDI(2,0,7)]
    p += [BNE(1,2,8), ADDI(30,30,1)]         # BNE tomado: no incrementa
    p += [BLT(1,2,8), ADDI(30,30,1)]         # BLT tomado (3<7)
    p += [BGE(2,1,8), ADDI(30,30,1)]         # BGE tomado (7>=3)

    # ── LUI / AUIPC ──
    # ADDI no puede encodear valores > 12 bits, así que verificamos via SRLI
    p += [LUI(1,0x12000)]        # x1 = 0x12000
    p += [SRLI(3,1,12)]          # x3 = 0x12000>>12 = 0x12 = 18
    check(p, 3, 0x12)
    p += [AUIPC(1,0)]            # x1 = PC actual (siempre > 0 acá)
    p += [BNE(1,0,8), ADDI(30,30,1)]   # si x1!=0 ok (no incrementa)

    # ── JAL / JALR ──
    # JAL: salta +8 (saltea un NOP), guarda PC+4 en x1
    p += [JAL(1,8)]    # x1 = PC+4, salta +8
    p += [NOP]         # no debe ejecutarse
    # verificamos que x1 apunta a la instrucción siguiente al JAL
    # JALR: ret (vuelve a pc+4 del JAL, o sea la instrucción post-NOP)
    # (no podemos verificar fácil sin un call/ret completo, así que solo
    #  verificamos que el JAL avanzó correctamente con un check del PC implícito)

    # ── Resultado final ──
    p += [ADDI(31,30,0)]  # x31 = cantidad de errores (0=OK)
    p += [EBREAK]

    write_bin("riscvtest.bin", p)

# ═══════════════════════════════════════════════════════════════════════════════
# TEST 2: suma 1..10 = 55 con loop
# Resultado: x31 = 1 (OK) o x31 = 0 (fail)
# ═══════════════════════════════════════════════════════════════════════════════
def gen_sum_loop():
    p = []
    # x1=i (1..10), x2=suma, x3=limite=10
    # Estructura: suma += i, luego i++, luego check.
    # Así el último paso útil es i=10: suma+=10, i→11, BGE(10,11) falla → sale.
    p += [ADDI(1,0,1)]        # [0]  i=1
    p += [ADDI(2,0,0)]        # [4]  suma=0
    p += [ADDI(3,0,10)]       # [8]  limite=10
    # loop @ [12]:
    p += [ADD(2,2,1)]         # [12] suma+=i
    p += [ADDI(1,1,1)]        # [16] i++
    p += [BGE(3,1,-8)]        # [20] if limite>=i → PC=20-8=12 ✓
    # post-loop:
    p += [ADDI(10,0,55)]      # [24] esperado=55
    p += [BNE(2,10,8)]        # [28] si suma!=55 → PC=36 (EBREAK con x31=0)
    p += [ADDI(31,0,1)]       # [32] x31=1 éxito
    p += [EBREAK]             # [36]

    write_bin("sum_loop.bin", p)

# ═══════════════════════════════════════════════════════════════════════════════
# TEST 3: store/load memory patterns
# ═══════════════════════════════════════════════════════════════════════════════
def gen_memtest():
    p = []
    p += [ADDI(30,0,0)]           # error_count=0
    p += [LUI(5,0x40000)]         # x5=0x40000 (área de datos)

    # Escribe patrón en memoria y lo vuelve a leer
    for i, val in enumerate([0,1,127,255,1024,0x7FFFF]):
        p += [ADDI(1,0,val), SW(1,5,i*4), LW(3,5,i*4)]
        check(p, 3, val)

    # Verifica que bytes consecutivos en memoria son independientes
    p += [ADDI(1,0,0xAA), SB(1,5,100)]
    p += [ADDI(1,0,0xBB), SB(1,5,101)]
    p += [LBU(3,5,100)];  check(p, 3, 0xAA)
    p += [LBU(3,5,101)];  check(p, 3, 0xBB)

    p += [ADDI(31,30,0)]  # x31=errores
    p += [EBREAK]

    write_bin("memtest.bin", p)

# ─── Main ─────────────────────────────────────────────────────────────────────
print("Generando tests:")
gen_riscvtest()
gen_sum_loop()
gen_memtest()
print("Listo.")

# crt0.s — Startup mínimo: inicializa sp y llama a main
.section .text.startup
.globl _start
_start:
    lui  sp, 0x100        # sp = 0x100000 (1MB, tope de memoria del simulador)
    call main
    ebreak                # por si main retorna

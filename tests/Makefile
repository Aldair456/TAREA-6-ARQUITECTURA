CC      = riscv64-unknown-elf-gcc
OBJCOPY = riscv64-unknown-elf-objcopy
OBJDUMP = riscv64-unknown-elf-objdump
CFLAGS  = -march=rv32i -mabi=ilp32 -nostdlib -nostartfiles -O1 -g
LDFLAGS = -T baremetal.ld -march=rv32i -mabi=ilp32 -nostdlib

SIM     = ../riscv-sim

# Archivos de inicio que inicializa el stack pointer
STARTUP = startup.s

all: riscvtest_asm.bin quicksort.bin symtree.bin \
     catedra_riscvtest.bin catedra_quicksort.bin catedra_symtree.bin

# ── riscvtest (assembly puro, no necesita crt0) ───────────────────────────
riscvtest_asm.elf: riscvtest.s baremetal.ld
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $<

riscvtest_asm.bin: riscvtest_asm.elf
	$(OBJCOPY) -O binary $< $@
	@echo "riscvtest_asm.bin listo"

riscvtest_asm.dis: riscvtest_asm.elf
	$(OBJDUMP) -d $< > $@

# ── quicksort (C bare-metal, necesita crt0 para inicializar sp) ───────────
quicksort.elf: crt0.s quicksort.c baremetal.ld
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ crt0.s quicksort.c

quicksort.bin: quicksort.elf
	$(OBJCOPY) -O binary $< $@
	@echo "quicksort.bin generado ($(shell wc -c < quicksort.bin) bytes)"

quicksort.dis: quicksort.elf
	$(OBJDUMP) -d $< > $@

# ── symtree ────────────────────────────────────────────────────────────────
symtree.elf: crt0.s symtree.c baremetal.ld
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ crt0.s symtree.c

symtree.bin: symtree.elf
	$(OBJCOPY) -O binary $< $@
	@echo "symtree.bin generado ($(shell wc -c < symtree.bin) bytes)"

symtree.dis: symtree.elf
	$(OBJDUMP) -d $< > $@

# ── Programas de la cátedra ───────────────────────────────────────────────
catedra_riscvtest.elf: catedra_riscvtest.s baremetal.ld
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $<

catedra_riscvtest.bin: catedra_riscvtest.elf
	$(OBJCOPY) -O binary $< $@

catedra_quicksort.elf: catedra_quicksort.s baremetal.ld
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $<

catedra_quicksort.bin: catedra_quicksort.elf
	$(OBJCOPY) -O binary $< $@

catedra_symtree.elf: catedra_symtree.s baremetal.ld
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $<

catedra_symtree.bin: catedra_symtree.elf
	$(OBJCOPY) -O binary $< $@

clean:
	rm -f *.elf *.bin *.dis

.PHONY: all clean

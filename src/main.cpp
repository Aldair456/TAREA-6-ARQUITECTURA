#include <cstdio>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <stdexcept>
#include <cstdint>
#include "memory.hpp"
#include "cpu.hpp"

struct Shell {
    Memory mem;
    CPU    core;

    Shell() : core(mem) {}
};

static std::vector<std::string> tokenize(const std::string& s) {
    std::istringstream in(s);
    std::vector<std::string> out;
    std::string t;
    while (in >> t) out.push_back(t);
    return out;
}

static uint32_t to_u32(const std::string& s) {
    return (uint32_t)std::stoul(s, nullptr, 0);
}

static void print_help() {
    puts(
        "Comandos del simulador:\n"
        "  load <bin>     mete un programa en memoria\n"
        "  run [n]        ejecuta todo o hasta n ciclos\n"
        "  step [n]       avanza de a uno (alias: s)\n"
        "  pc             donde esta el puntero\n"
        "  regs           lista x0..x31 (alias: r)\n"
        "  mem <dir> [n]  hexdump (alias: m)\n"
        "  help           esto\n"
        "  quit           salir (exit, q)"
    );
}

static void hexdump(const Memory& mem, uint32_t base, uint32_t nbytes) {
    uint32_t from = base & ~0xFu;
    uint32_t upto  = from + nbytes;

    for (uint32_t row = from; row < upto; row += 16) {
        printf("  0x%08X: ", row);

        for (int col = 0; col < 16; col++) {
            uint32_t pos = row + col;
            if (pos < upto && pos < Memory::CAPACITY)
                printf("%02X ", mem.rb(pos));
            else
                printf("   ");
            if (col == 7) putchar(' ');
        }

        fputs(" |", stdout);
        for (int col = 0; col < 16; col++) {
            uint32_t pos = row + col;
            if (pos < upto && pos < Memory::CAPACITY) {
                uint8_t b = mem.rb(pos);
                putchar((b >= 32 && b < 127) ? b : '.');
            } else {
                putchar(' ');
            }
        }
        puts("|");
    }
}

static uint64_t run_until(CPU& cpu, uint64_t limit) {
    uint64_t n = 0;
    while (n < limit && cpu.step()) n++;
    return n;
}

static void repl(Shell& sh, bool ya_cargado) {
    puts("=== sim riscv rv32i ===");
    puts(ya_cargado ? "bin listo, pc en 0" : "sin bin, usa load <archivo>");

    std::string line;
    while (true) {
        fputs("riscv> ", stdout);
        fflush(stdout);

        if (!std::getline(std::cin, line)) break;
        if (line.empty()) continue;

        auto parts = tokenize(line);
        if (parts.empty()) continue;

        const std::string& verb = parts[0];

        try {
            if (verb == "load") {
                if (parts.size() < 2) { puts("falta el archivo"); continue; }
                sh.core.load_binary(parts[1]);

            } else if (verb == "run") {
                if (sh.core.stopped()) { puts("parado, hace load de nuevo"); continue; }
                uint64_t cap = parts.size() >= 2 ? std::stoull(parts[1]) : ~0ull;
                uint64_t k = run_until(sh.core, cap);
                printf("listo. pasos=%llu  pc=0x%08X\n",
                       (unsigned long long)k, sh.core.pc());

            } else if (verb == "step" || verb == "s") {
                if (sh.core.stopped()) { puts("parado, hace load de nuevo"); continue; }
                uint32_t want = parts.size() >= 2 ? to_u32(parts[1]) : 1;
                uint32_t got = 0;
                for (; got < want && sh.core.step(); got++) {}
                printf("pc=0x%08X (%u paso%s)\n",
                       sh.core.pc(), got, got == 1 ? "" : "s");

            } else if (verb == "pc") {
                printf("pc=0x%08X\n", sh.core.pc());

            } else if (verb == "regs" || verb == "r") {
                sh.core.show_regs();

            } else if (verb == "mem" || verb == "m") {
                if (parts.size() < 2) { puts("mem <addr> [bytes]"); continue; }
                uint32_t addr = to_u32(parts[1]);
                uint32_t n = parts.size() >= 3 ? to_u32(parts[2]) : 64;
                hexdump(sh.mem, addr, n);

            } else if (verb == "reset") {
                puts("no hay reset solo, volve a hacer load");

            } else if (verb == "help" || verb == "h") {
                print_help();

            } else if (verb == "exit" || verb == "quit" || verb == "q") {
                puts("nos vemos");
                break;

            } else {
                printf("'%s' no lo conozco, prueba help\n", verb.c_str());
            }
        } catch (const std::exception& e) {
            printf("ups: %s\n", e.what());
        }
    }
}

int main(int argc, char** argv) {
    Shell sh;
    bool ok = false;

    if (argc > 1) {
        try {
            sh.core.load_binary(argv[1]);
            ok = true;
        } catch (const std::exception& e) {
            fprintf(stderr, "load fallo: %s\n", e.what());
            return 1;
        }
    }

    repl(sh, ok);
    return 0;
}

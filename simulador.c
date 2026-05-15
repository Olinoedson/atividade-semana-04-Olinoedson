#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define MEM_SIZE 256
#define NUM_REGS 8

// ======================
// Estado do simulador
// ======================
uint16_t memory[MEM_SIZE];
uint16_t regs[NUM_REGS];
uint16_t PC = 0;
int running = 1;

// ======================
// Loader (.hex)
// ======================
void load_hex(const char *filename) {
    FILE *file = fopen(filename, "r");

    if (!file) {
        printf("Erro ao abrir arquivo\n");
        exit(1);
    }

    char line[100];
    int addr = 0;

    while (fgets(line, sizeof(line), file)) {
        uint16_t value;
        sscanf(line, "%hx", &value);
        memory[addr++] = value;
    }

    fclose(file);

    PC = 0;
}

// ======================
// Fetch
// ======================
uint16_t fetch() {
    return memory[PC];
}

// ======================
// Decode + Execute
// ======================
void execute(uint16_t instr) {

    uint16_t opcode = (instr >> 12) & 0xF;

    printf("\nPC=%02X | INSTR=%04X | OPCODE=%X\n",
           PC, instr, opcode);

    switch (opcode) {

        // ======================
        // 0x0 = HALT
        // ======================
        case 0x0:
            printf("HALT\n");
            running = 0;
            break;

        // ======================
        // 0x1 = ADD Rdest, R1, R2
        // ======================
        case 0x1: {

            uint16_t rd = (instr >> 8) & 0x7;
            uint16_t r1 = (instr >> 4) & 0x7;
            uint16_t r2 = instr & 0x7;

            regs[rd] = regs[r1] + regs[r2];

            printf("ADD R%d = R%d + R%d -> %d\n",
                   rd, r1, r2, regs[rd]);

            PC++;
            break;
        }

        // ======================
        // 0x2 = LOADI Rdest, imediato
        // ======================
        case 0x2: {

            uint16_t rd = (instr >> 8) & 0x7;
            uint16_t imm = instr & 0xFF;

            regs[rd] = imm;

            printf("LOADI R%d = %d\n", rd, imm);

            PC++;
            break;
        }

        // ======================
        // 0x3 = JMP endereço
        // ======================
        case 0x3: {

            uint16_t addr = instr & 0x0FFF;

            printf("JMP -> %d\n", addr);

            PC = addr;
            break;
        }

        // ======================
        // 0x4 = BEQ R1, R2, addr
        // ======================
        case 0x4: {

            uint16_t r1 = (instr >> 8) & 0x7;
            uint16_t r2 = (instr >> 4) & 0x7;
            uint16_t addr = instr & 0xF;

            if (regs[r1] == regs[r2]) {

                printf("BEQ verdadeiro -> %d\n", addr);

                PC = addr;

            } else {

                printf("BEQ falso\n");

                PC++;
            }

            break;
        }

        // ======================
        // 0x5 = LOAD Rdest, addr
        // ======================
        case 0x5: {

            uint16_t rd = (instr >> 8) & 0x7;
            uint16_t addr = instr & 0xFF;

            regs[rd] = memory[addr];

            printf("LOAD R%d = MEM[%d] -> %d\n",
                   rd, addr, regs[rd]);

            PC++;
            break;
        }

        // ======================
        // 0x6 = STORE Rsrc, addr
        // ======================
        case 0x6: {

            uint16_t rs = (instr >> 8) & 0x7;
            uint16_t addr = instr & 0xFF;

            memory[addr] = regs[rs];

            printf("STORE MEM[%d] = %d\n",
                   addr, regs[rs]);

            PC++;
            break;
        }

        // ======================
        // Opcode inválido
        // ======================
        default:
            printf("Opcode desconhecido\n");
            running = 0;
            break;
    }
}

// ======================
// Loop principal
// ======================
void run() {

    while (running) {

        uint16_t instr = fetch();

        execute(instr);
    }
}

// ======================
// Debug registradores
// ======================
void print_regs() {

    printf("\n===== REGISTRADORES =====\n");

    for (int i = 0; i < NUM_REGS; i++) {

        printf("R%d: %d\n", i, regs[i]);
    }
}

// ======================
// Debug memória
// ======================
void print_memory() {

    printf("\n===== MEMÓRIA =====\n");

    for (int i = 0; i < 32; i++) {

        printf("MEM[%d] = %d\n", i, memory[i]);
    }
}

// ======================
// Main
// ======================
int main() {

    memset(memory, 0, sizeof(memory));
    memset(regs, 0, sizeof(regs));

    load_hex("program.hex");

    run();

    print_regs();

    print_memory();

    return 0;
}
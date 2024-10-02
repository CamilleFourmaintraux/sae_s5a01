#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "disas_riscV_v1.c"

#define UNKNOW_VALUE "UNKNOWN"
#define DEFAULT_MEMORY_SIZE (512 * 1024) // 512 KB
#define RESET_ADDRESS 0x100

// Structure du processeur RISC-V RV32I
struct riscv_cpu {
    uint32_t regs[32]; // 32 registres de 32 bits
    uint32_t pc;       // Compteur de programme
};

// Modélisation de la mémoire
char *memory = NULL;
size_t memory_size = DEFAULT_MEMORY_SIZE; // Taille par défaut de 512KB

// Instruction set déjà défini

void execute_add(struct riscv_cpu *state, uint8_t rd, uint8_t rs1, uint8_t rs2);
void execute_sub(struct riscv_cpu *state, uint8_t rd, uint8_t rs1, uint8_t rs2);
void execute(uint32_t instruction, struct riscv_cpu *state, char *memory);
void print_cpu_state(struct riscv_cpu *state);
void step(struct riscv_cpu *state, char *memory);
void emu_loop(struct riscv_cpu *state, char *memory);
void load_program(const char *filename, char *memory);

// Fonctions pour exécuter les instructions
void execute_add(struct riscv_cpu *state, uint8_t rd, uint8_t rs1, uint8_t rs2) {
    state->regs[rd] = state->regs[rs1] + state->regs[rs2];
}

void execute_sub(struct riscv_cpu *state, uint8_t rd, uint8_t rs1, uint8_t rs2) {
    state->regs[rd] = state->regs[rs1] - state->regs[rs2];
}

// Fonction d'exécution des instructions
void execute(uint32_t instruction, struct riscv_cpu *state, char *memory) {
    uint8_t opcode = get_opcode(instruction);
    const char *encoding = get_instruction_encoding(get_instruction_name(opcode));
    
    if (strcmp(encoding, "R") == 0) {
        disassemble_r_type(instruction, state->pc);
        // Exécution des instructions de type R
        uint8_t rd = (instruction >> 7) & 0x1F;
        uint8_t rs1 = (instruction >> 15) & 0x1F;
        uint8_t rs2 = (instruction >> 20) & 0x1F;
        uint8_t funct3 = get_funct3(instruction);
        uint8_t funct7 = get_funct7(instruction);
        
        if (funct3 == 0 && funct7 == 0x00) {
            execute_add(state, rd, rs1, rs2);
        } else if (funct3 == 0 && funct7 == 0x20) {
            execute_sub(state, rd, rs1, rs2);
        }
        // Ajout d'autres instructions
    } else if (strcmp(encoding, "I") == 0) {
        disassemble_i_type(instruction, state->pc);
        // Exécution des instructions de type I
        // ...
    }
    // Ajout de la gestion des autres types d'instructions
}

// Fonction d'affichage de l'état du processeur
void print_cpu_state(struct riscv_cpu *state) {
    printf("PC: 0x%08x\n", state->pc);
    for (int i = 0; i < 32; i++) {
        printf("x%d: 0x%08x\n", i, state->regs[i]);
    }
}

// Fonction d'exécution pas à pas
void step(struct riscv_cpu *state, char *memory) {
    uint32_t instruction = *(uint32_t *)&memory[state->pc];
    printf("Instruction à exécuter: 0x%08x\n", instruction);
    execute(instruction, state, memory);
    state->pc += 4; // Passage à l'instruction suivante (ou selon l'instruction)
}

// Boucle principale d'émulation
void emu_loop(struct riscv_cpu *state, char *memory) {
    for (;;) {
        step(state, memory); // Exécution pas à pas
        // Ajouter la gestion des commandes pas à pas
    }
}

// Fonction pour charger un fichier binaire dans la mémoire
void load_program(const char *filename, char *memory) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    fread(memory, 1, memory_size, file);
    fclose(file);
}

//Attention, programme non fonctionnel pour le moment
// Fonction principale
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <BIN_FILE> [options]\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Allocation de la mémoire
    memory = (char *)malloc(memory_size);
    if (memory == NULL) {
        perror("Failed to allocate memory");
        return EXIT_FAILURE;
    }

    // Initialisation du processeur
    struct riscv_cpu cpu = { .pc = RESET_ADDRESS };

    // Chargement du programme binaire dans la mémoire
    load_program(argv[1], memory);

    // Démarrage de l'émulation
    emu_loop(&cpu, memory);

    // Libération de la mémoire
    free(memory);
    return EXIT_SUCCESS;
}

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define UNKNOW_VALUE "UNKNOWN"

// Déclaration des registres
const char* registers[] = {
    "x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7", "x8", "x9",
    "x10", "x11", "x12", "x13", "x14", "x15", "x16", "x17", "x18", "x19",
    "x20", "x21", "x22", "x23", "x24", "x25", "x26", "x27", "x28", "x29",
    "x30", "x31"
};

// Structure contenant les informations d'une instruction RISC-V
typedef struct {
    const char *name;
    const char *encoding;
} Instruction;

// Correspondance entre instructions et encodages
Instruction instructions[] = {
    {"BRANCH", "S_B"}, {"JALR", "I"}, {"LOAD", "I"}, {"MISC-MEM", "I"},
    {"OP-IMM", "I"}, {"SYSTEM", "I"}, {"JAL", "U_J"}, {"OP", "R"},
    {"STORE", "S"}, {"AUIPC", "U"}, {"LUI", "U"}
};

// Récupère les 7 bits de l'opcode à partir de l'instruction de 32 bits
uint8_t get_opcode(uint32_t instruction) {
    return instruction & 0x7F;
}

// Fonction qui associe l'opcode au type d'instruction
const char* get_instruction_name(uint8_t opcode) {
    switch(opcode) {
        case 0x63: return "BRANCH";
        case 0x67: return "JALR";
        case 0x03: return "LOAD";
        case 0x0F: return "MISC-MEM";
        case 0x13: return "OP-IMM";
        case 0x73: return "SYSTEM";
        case 0x6F: return "JAL";
        case 0x33: return "OP";
        case 0x23: return "STORE";
        case 0x17: return "AUIPC";
        case 0x37: return "LUI";
        default: return UNKNOW_VALUE;
    }
}

// Récupère le type d'encodage associé au nom de l'instruction
const char* get_instruction_encoding(const char *instruction_name) {
    for (int i = 0; i < sizeof(instructions) / sizeof(instructions[0]); i++) {
        if (strcmp(instructions[i].name, instruction_name) == 0) {
            return instructions[i].encoding;
        }
    }
    return UNKNOW_VALUE;
}

// Récupère les bits funct3 d'une instruction de 32 bits
uint8_t get_funct3(uint32_t instruction) {
    return (instruction >> 12) & 0x07;
}

// Récupère les bits funct7 d'une instruction de 32 bits
uint8_t get_funct7(uint32_t instruction) {
    return (instruction >> 25) & 0x7F;
}

// Décodage immédiat des instructions I-Type
int32_t get_imm_i(uint32_t instruction) {
    return (int32_t)(instruction >> 20);
}

// Décodage immédiat des instructions S-Type (store)
int32_t get_imm_s(uint32_t instruction) {
    int32_t imm = ((instruction >> 7) & 0x1F) | ((instruction >> 25) << 5);
    return imm;
}


// Désassemble une instruction de type R
void disassemble_r_type(uint32_t instruction, size_t offset) {
    uint8_t funct3 = get_funct3(instruction);
    uint8_t funct7 = get_funct7(instruction);
    uint8_t rd = (instruction >> 7) & 0x1F;
    uint8_t rs1 = (instruction >> 15) & 0x1F;
    uint8_t rs2 = (instruction >> 20) & 0x1F;
   
    const char *mnemonic = "UNKNOWN";
   
    if (funct3 == 0 && funct7 == 0x00) mnemonic = "add";
    else if (funct3 == 0 && funct7 == 0x20) mnemonic = "sub";
    else if (funct3 == 1) mnemonic = "sll";
    else if (funct3 == 2) mnemonic = "slt";
    else if (funct3 == 3) mnemonic = "sltu";
    else if (funct3 == 4) mnemonic = "xor";
    else if (funct3 == 5 && funct7 == 0x00) mnemonic = "srl";
    else if (funct3 == 5 && funct7 == 0x20) mnemonic = "sra";
    else if (funct3 == 6) mnemonic = "or";
    else if (funct3 == 7) mnemonic = "and";
   
    printf("%08zx: %s %s, %s, %s\n", offset, mnemonic, registers[rd], registers[rs1], registers[rs2]);
}

// Désassemble une instruction de type I
void disassemble_i_type(uint32_t instruction, size_t offset) {
    uint8_t funct3 = get_funct3(instruction);
    uint8_t rd = (instruction >> 7) & 0x1F;
    uint8_t rs1 = (instruction >> 15) & 0x1F;
    int32_t imm = get_imm_i(instruction);
   
    const char *mnemonic = "UNKNOWN";
   
    if (funct3 == 0) mnemonic = "addi";
    else if (funct3 == 2) mnemonic = "slti";
    else if (funct3 == 3) mnemonic = "sltiu";
    else if (funct3 == 4) mnemonic = "xori";
    else if (funct3 == 6) mnemonic = "ori";
    else if (funct3 == 7) mnemonic = "andi";
   
    printf("%08zx: %s %s, %s, %d // 0x%x\n", offset, mnemonic, registers[rd], registers[rs1], imm, imm);
}

// Désassemble une instruction de type U (lui et auipc)
void disassemble_u_type(uint32_t instruction, size_t offset) {
    uint8_t rd = (instruction >> 7) & 0x1F;
    int32_t imm = instruction & 0xFFFFF000;
   
    const char *mnemonic = (get_opcode(instruction) == 0x37) ? "lui" : "auipc";
   
    printf("%08zx: %s %s, %d // 0x%x\n", offset, mnemonic, registers[rd], imm, imm);
}

// Fonction principale de désassemblage du fichier
void disassemble_file(const char *filename) {
    FILE *input_file = fopen(filename, "rb");
    if (input_file == NULL) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    uint32_t instruction;
    size_t offset = 0;

    while (fread(&instruction, sizeof(instruction), 1, input_file) == 1) {
        uint8_t opcode = get_opcode(instruction);
        const char *encoding = get_instruction_encoding(get_instruction_name(opcode));

        if (strcmp(encoding, "R") == 0) {
            disassemble_r_type(instruction, offset);
        } else if (strcmp(encoding, "I") == 0) {
            disassemble_i_type(instruction, offset);
        } else if (strcmp(encoding, "U") == 0) {
            disassemble_u_type(instruction, offset);
        } else {
            printf("%08zx: UNKNOWN INSTRUCTION\n", offset);
        }

        offset += sizeof(instruction);
    }

    fclose(input_file);
}

// Fonction pour afficher l'aide
void print_help() {
    printf("Usage: disas [OPTIONS] <BIN_FILE>\n");
    printf("Un désassembleur RISC-V pour le jeu d'instruction RV32I\n");
    printf("Options:\n");
    printf("  -h   Affiche ce message d'aide\n");
}

// Fonction principale
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Error: Missing file argument.\n");
        print_help();
        return EXIT_FAILURE;
    }

    if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0) {
        print_help();
        return EXIT_SUCCESS;
    }

    disassemble_file(argv[1]);

    return EXIT_SUCCESS;
}
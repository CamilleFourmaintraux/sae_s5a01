#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define UNKNOW_VALUE "UNKNOWN"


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
   
    printf("%08zx: %s x%d, x%d, x%d\n", offset, mnemonic, rd, rs1, rs2);
}

// Désassemble une instruction de type I
void disassemble_i_type(uint32_t instruction, size_t offset) {
    uint8_t funct3 = get_funct3(instruction);
    uint8_t funct7 = get_funct7(instruction);
    uint8_t rd = (instruction >> 7) & 0x1F;
    uint8_t rs1 = (instruction >> 15) & 0x1F;
    int32_t imm = get_imm_i(instruction);

    uint8_t opcode = get_opcode(instruction);

    const char *mnemonic = "UNKNOWN";

    if (opcode==19){
        if (funct3 == 0) mnemonic = "addi";
        else if (funct3 == 1) mnemonic = "slli";
        else if (funct3 == 2) mnemonic = "slti";
        else if (funct3 == 3) mnemonic = "sltiu";
        else if (funct3 == 4) mnemonic = "xori";
        else if (funct3 == 6) mnemonic = "ori";
        else if (funct3 == 7) mnemonic = "andi";
        else if (funct3 == 5 && funct7 == 0x00) mnemonic = "srli";
        else if (funct3 == 5 && funct7 == 0x20) mnemonic = "srai";
    }
    else if (opcode==3){
        if (funct3 == 0) mnemonic = "lb";
        else if (funct3 == 1) mnemonic = "lh";
        else if (funct3 == 2) mnemonic = "lw";
        else if (funct3 == 4) mnemonic = "lbu";
        else if (funct3 == 5) mnemonic = "lhu";
    }
    else if (opcode==15) mnemonic = "fence";
    else if (opcode==103) mnemonic = "jalr";
    else if (opcode==115){
        mnemonic = "ebreak";
        printf("%08zx: %s\n", offset, mnemonic);
        return;
    };
   
    printf("%08zx: %s x%d, x%d, %d // 0x%x\n", offset, mnemonic, rd, rs1, imm, imm);
}

// Désassemble une instruction de type U (lui et auipc)
void disassemble_u_type(uint32_t instruction, size_t offset) {
   uint8_t rd = (instruction >> 7) & 0x1F;
    int32_t imm = instruction & 0xFFFFF000;
   
    const char *mnemonic = (get_opcode(instruction) == 0x37) ? "lui" : "auipc";
   
    printf("%08zx: %s x%d, %d // 0x%x\n", offset, mnemonic, rd, imm, imm);
}

// Désassemble une instruction de type U_J (jal)
void disassemble_uj_type(uint32_t instruction, size_t offset) {
    /*
    uint8_t rd = (instruction >> 7) & 0x1F;
    uint32_t imm_1 = (instruction >> 12) & 0xff;
    uint32_t imm_2 = (instruction >> 20) & 0x1;
    uint32_t imm_3 = (instruction >> 21) & 0x2ff;
    uint32_t imm_4 = (instruction >> 31) & 0x1;
    uint32_t imm = imm_4 << 24 | imm_3 << 14 | imm_2 << 5 | imm_1;
    */
    // Extraction des champs de l'instruction U_J
    uint32_t opcode = instruction & 0x7F;          // bits [6:0]
    uint32_t rd = (instruction >> 7) & 0x1F;       // bits [11:7]
    
    // Extraction des différents fragments de l'immédiat
    uint32_t imm20 = (instruction >> 31) & 0x1;    // bit [31]
    uint32_t imm10_1 = (instruction >> 21) & 0x3FF; // bits [30:21]
    uint32_t imm11 = (instruction >> 20) & 0x1;    // bit [20]
    uint32_t imm19_12 = (instruction >> 12) & 0xFF; // bits [19:12]
    
    // Reconstruction du décalage immédiat signé (21 bits)
    int32_t imm = (imm20 << 20) | (imm19_12 << 12) | (imm11 << 11) | (imm10_1 << 1);
    
    // Étendre le signe pour obtenir un offset signé 32 bits
    if (imm20) {
        imm |= 0xFFE00000;  // Si imm[20] est 1, alors on propage le signe sur les 21 bits
    }

    // Afficher les informations décodées
    const char *mnemonic = get_instruction_name(opcode);
    printf("%08zx: %s x%d, %d // 0x%x\n", offset, mnemonic, rd, imm, imm);
}

// Désassemble une instruction de type S_B
void disassemble_s_type(uint32_t instruction, size_t offset) {
    uint8_t imm_1 = (instruction >> 7) & 0x1f;
    uint8_t rs1 = (instruction >> 15) & 0x1f;
    uint8_t rs2 = (instruction >> 20) & 0x1f;
    uint8_t imm_2 = (instruction >> 25) & 0x7f;
    uint16_t imm = (imm_2 << 5) | imm_1;
   
    const char *mnemonic = get_instruction_name(get_opcode(instruction));
   
    printf("%08zx: %s x%d, x%d, %d // 0x%x\n", offset, mnemonic, rs1, rs2, imm, imm);
}

// Désassemble une instruction de type S_B
void disassemble_sb_type(uint32_t instruction, size_t offset) {
    uint8_t imm_1 = (instruction >> 7) & 0x1;
    uint8_t imm_2 = (instruction >> 8) & 0xf;
    uint8_t rs1 = (instruction >> 15) & 0x1f;
    uint8_t rs2 = (instruction >> 20) & 0x1f;
    uint8_t imm_3 = (instruction >> 25) & 0x2f;
    uint8_t imm_4 = (instruction >> 31) & 0x1;
    uint16_t imm = (imm_4 << 11) | (imm_3 << 5) | (imm_2 << 1) | imm_1;

   
    const char *mnemonic = get_instruction_name(get_opcode(instruction));
   
    printf("%08zx: %s x%d, x%d, %d // 0x%x\n", offset, mnemonic, rs1, rs2, imm, imm);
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
        } else if (strcmp(encoding, "U_J") == 0) {
            disassemble_uj_type(instruction, offset);
        } else if (strcmp(encoding, "S") == 0) {
            disassemble_s_type(instruction, offset);
        } else if (strcmp(encoding, "S_B") == 0) {
            disassemble_s_type(instruction, offset);
        } else {
            printf("%08zx: unknown instruction %08x\n", offset,instruction);
        };
        offset += sizeof(instruction);
    }

    fclose(input_file);
}

/*
00000000: addi         x1, x0, 100	// 0x64
00000004: addi         x2, x0, 200	// 0xc8
00000008: addi         x10, x0, 4	// 0x4
0000000c: slli         x0, x0, 31	// 0x1f
00000010: ebreak
00000014: srai         x0, x0, 1031	// 0x407
00000018: jal          x0, 0		// 0x0
0000001c: jalr         x0, x1, 0	// 0x0
instruction set error: invalid opcode: error value: 0x48 for 6c6c6548 at offset 00000020
00000024: jal          x0, 470774		// 0x72ef6
instruction set error: invalid opcode: error value: 0x72 for 21646c72 at offset 00000028
instruction set error: invalid opcode: error value: 0x0 for 00000000 at offset 0000002c
*/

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
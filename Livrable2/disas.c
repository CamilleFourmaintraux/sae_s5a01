#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include <stdbool.h>

typedef struct instruction
{
    char *inst_name;
    char *opcode_name;
    uint8_t opcode_val;
    char *encoding_type;
    uint8_t funct3;
    uint8_t funct7;
} instruction;

int decode_riscv(const char *binary_file);
int read_32b(const uint32_t word, uint32_t offset);
void uint32_t_to_array(uint32_t word, int bits[]);
int array_to_int(int *bits, int size);
void print_bits(int bits[], int size);
void print_instruction(instruction inst);
int filter(instruction *src, int size_src, instruction *dest, int filter, uint8_t val);
int slice_instructions(instruction *src, instruction *dest, int start, int end);
int slice_ints(int *src, int *dest, int start, int end);
void decode_R(uint32_t offset, uint32_t word, instruction *insts_R, int size);
void decode_I(uint32_t offset, uint32_t word, instruction *insts_I, int size);
void decode_S(uint32_t offset, uint32_t word, instruction *insts_S, int size);
void decode_U(uint32_t offset, uint32_t word, instruction *insts_U, int size);
void decode_S_B(uint32_t offset, uint32_t word, instruction *insts_S, int size);
void decode_U_J(uint32_t offset, uint32_t word, instruction *insts_U, int size);
void to_lowercase(char *string, char *lowercase);



#define DESC "Un décodeur d'instruction RISC-V RV32I\n\
Utilisation: decode_riscv [OPTIONS] FICHIER_BIN\n\
Arguments:\n\
\tFICHIER_BIN Un fichier au format binaire contenant les instructions à décoder\n\
Options:\n\
\t--help -h Affiche ce message d'aide\n"

enum filters
{
    OPCODE = 0,
    FUNCT_3 = 1,
    FUNCT_7 = 2,
};

struct instruction insts[] = {
    {"BEQ", "BRANCH", 0b1100011, "S_B", 0b000},
    {"BNE", "BRANCH", 0b1100011, "S_B", 0b001},
    {"BLT", "BRANCH", 0b1100011, "S_B", 0b100},
    {"BGE", "BRANCH", 0b1100011, "S_B", 0b101},
    {"BLTU", "BRANCH", 0b1100011, "S_B", 0b110},
    {"BGEU", "BRANCH", 0b1100011, "S_B", 0b111},
    {"LB", "LOAD", 0b0000011, "I", 0b000},
    {"LH", "LOAD", 0b0000011, "I", 0b001},
    {"LW", "LOAD", 0b0000011, "I", 0b010},
    {"LBU", "LOAD", 0b0000011, "I", 0b100},
    {"LHU", "LOAD", 0b0000011, "I", 0b101},
    {"FENCE", "MISC-MEM", 0b0001111, "I", 0b000},
    {"ADDI", "OP-IMM", 0b0010011, "I", 0b000},
    {"SLTIU", "OP-IMM", 0b0010011, "I", 0b010},
    {"SLTI", "OP-IMM", 0b0010011, "I", 0b011},
    {"XORI", "OP-IMM", 0b0010011, "I", 0b100},
    {"ORI", "OP-IMM", 0b0010011, "I", 0b110},
    {"ANDI", "OP-IMM", 0b0010011, "I", 0b111},
    {"SLLI", "OP-IMM", 0b0010011, "I", 0b001},
    {"SRLI", "OP-IMM", 0b0010011, "I", 0b101, 0b0000000},
    {"SRAI", "OP-IMM", 0b0010011, "I", 0b101, 0b0100000},
    {"JALR", "JALR", 0b1100111, "I"},
    {"EBREAK", "SYSTEM", 0b1110011, "I", 0b000, 0b000000000001},
    {"JAL", "JAL", 0b1101111, "U_J"},
    {"ADD", "OP", 0b0110011, "R", 0b000, 0b0000000},
    {"SUB", "OP", 0b0110011, "R", 0b000, 0b0100000},
    {"SLL", "OP", 0b0110011, "R", 0b001},
    {"SLT", "OP", 0b0110011, "R", 0b010},
    {"SLTU", "OP", 0b0110011, "R", 0b011},
    {"XOR", "OP", 0b0110011, "R", 0b100},
    {"SRL", "OP", 0b0110011, "R", 0b101, 0b0000000},
    {"SRA", "OP", 0b0110011, "R", 0b101, 0b0100000},
    {"OR", "OP", 0b0110011, "R", 0b110},
    {"AND", "OP", 0b0110011, "R", 0b111},
    {"SB", "STORE", 0b0100011, "S", 0b000},
    {"SH", "STORE", 0b0100011, "S", 0b001},
    {"SW", "STORE", 0b0100011, "S", 0b010},
    {"AUIPC", "AUIPC", 0b0010111, "U"},
    {"LUI", "LUI", 0b0110111, "U"},
};
const int SIZE_INSTS = sizeof(insts) / sizeof(insts[0]);

enum inst_opcodes
{
    BRANCH = 0b1100011,
    JALR = 0b1100111,
    LOAD = 0b0000011,
    MISC_MEM = 0b0001111,
    OP_IMM = 0b0010011,
    SYSTEM = 0b1110011,
    JAL = 0b1101111,
    OP = 0b0110011,
    STORE = 0b0100011,
    AUIPC = 0b0010111,
    LUI = 0b0110111
};

int main(int argc, char const *argv[])
{
    if (argc < 2)
    {
        printf("error : invalid parameter.\n");
        printf(DESC);
        return EXIT_FAILURE;
    }
    const char *arg = argv[1];
    if (arg[0] == '-')
    {
        if (strcmp("-h", arg) == 0 || strcmp("--help", arg) == 0)
        {
            printf(DESC);
            return EXIT_SUCCESS;
        }
        else
        {
            printf("error : invalid parameter \"%s\".\n", arg);
            printf(DESC);
            return EXIT_FAILURE;
        }
    }
    else
    {
        return decode_riscv(argv[1]);
    }

    /* int size = sizeof(insts) / sizeof(insts[0]);
    for(int i = 0; i < size; i++)
    {
        print_instruction(insts[i]);
    } */

    return EXIT_SUCCESS;
}

void print_instruction(instruction inst)
{
    printf("inst_name: %s\topcode_name: %s\tencoding_type: %s\tfunct3: %02x\tfunct7: %02x\n",
           inst.inst_name,
           inst.opcode_name,
           inst.encoding_type,
           inst.funct3,
           inst.funct7);
}

int decode_riscv(const char *binary_file_name)
{
    FILE *file = fopen(binary_file_name, "rb");
    if (file == NULL)
    {
        perror("error : Cannot open this file");
        return EXIT_FAILURE;
    }
    uint32_t word;
    uint32_t offset = 0;
    while (fread(&word, sizeof(uint32_t), 1, file) == 1)
    {
        read_32b(word, offset);
        offset += 4;
    }
    fclose(file);
    return EXIT_SUCCESS;
}

int read_32b(const uint32_t word, uint32_t offset)
{
    uint8_t opcode_val = word & 0x7f;

    // get instructions list by opcode
    instruction filtered_insts[SIZE_INSTS];
    int size = filter(insts, SIZE_INSTS, filtered_insts, OPCODE, opcode_val);


    if (!size)
    {
        printf("Intruction 0x%08x is not supported for word %08x at offset %08x ", word, word, offset);
    }
    else
    {
        char *et = filtered_insts[0].encoding_type;
        if (strcmp(et,"R") == 0)
        {
            decode_R(offset, word, filtered_insts, size);
        }
        else if (strcmp(et,"I") == 0)
        {
            decode_I(offset, word, filtered_insts, size);
        }
        else if (strcmp(et,"S") == 0)
        {
            decode_S(offset, word, filtered_insts, size);
        }
        else if (strcmp(et,"U") == 0)
        {
            decode_U(offset, word, filtered_insts, size);
        }
        else if (strcmp(et,"S_B") == 0)
        {
            decode_S_B(offset, word, filtered_insts, size);
        }
        else if (strcmp(et,"U_J") == 0)
        {
            decode_U_J(offset, word, filtered_insts, size);
        }
    }
    printf("\n");
    return EXIT_SUCCESS;
}

int filter(instruction *src, int size_src, instruction *dest, int filter, uint8_t val)
{
    int index = 0;
    for (int i = 0; i < size_src; i++)
    {
        instruction inst = src[i];
        // printf("%02x, %02x, %d\n", val, inst.opcode_val, val == inst.opcode_val);
        uint8_t val_to_comp;
        switch (filter)
        {
            case OPCODE:
            val_to_comp = inst.opcode_val;
                break;
            case FUNCT_3:
            val_to_comp = inst.funct3;
                break;
            case FUNCT_7:
            val_to_comp = inst.funct7;
                break;
            default:
            val_to_comp = 0;
                break;
        }

        if (val_to_comp == val)
        {
            dest[index++] = src[i];
        }
    }
    return index;
}

void decode_R(uint32_t offset, uint32_t word, instruction *insts_R, int size)
{
    uint8_t rd = (word >> 7) & 0x1f;
    uint8_t funct3 = (word >> 12) & 0x3;
    uint8_t rs1 = (word >> 15) & 0x1f;
    uint8_t rs2 = (word >> 20) & 0x1f;
    uint8_t funct7 = (word >> 25) & 0x7f;

    instruction final_inst;
    bool inst_found = false;

    if (size == 1)
    {
        final_inst = insts_R[0];
        inst_found = true;
    }

    instruction f_f3[size];
    if((size = filter(insts_R, size, f_f3, FUNCT_3, funct3)) == 1 && !inst_found)
    {
        final_inst = f_f3[0];
        inst_found = true;
    }
    
    instruction f_f7[size];
    if((size = filter(f_f3, size, f_f7, FUNCT_7, funct7)) == 1 && !inst_found)
    {
        final_inst = f_f7[0];
        inst_found = true;
    }

    char name[strlen(final_inst.inst_name)];
    to_lowercase(final_inst.inst_name, name);
    
    printf("%08x: %s\t\tx%d, x%d, x%d", offset, name, rd, rs1, rs2);
}

void decode_I(uint32_t offset, uint32_t word, instruction *insts_I, int size)
{
    uint8_t rd = (word >> 7) & 0x1f;
    uint8_t funct3 = (word >> 12) & 0x7;
    uint8_t rs1 = (word >> 15) & 0x1f;
    uint8_t imm = (word >> 20) & 0x7ff;
    uint8_t funct7 = (word >> 25) & 0x7f;

    instruction final_inst;
    bool inst_found = false;

    if (size == 1)
    {
        final_inst = insts_I[0];
        inst_found = true;
    }

    // printf("\n");
    // printf("funct3 : %02x, funct7 : %02x\n", funct3, funct7);
    // for(int i = 0; i < size; i++)
    // {
    //     print_instruction(insts_I[i]);
    // }
    // printf("\n");

    instruction f_f3[size];
    if((size = filter(insts_I, size, f_f3, FUNCT_3, funct3)) == 1 && !inst_found)
    {
        final_inst = f_f3[0];
        inst_found = true;
    }
    

    instruction f_f7[size];
    if((size = filter(f_f3, size, f_f7, FUNCT_7, funct7)) == 1 && !inst_found)
    {
        final_inst = f_f7[0];
        inst_found = true;
    }
    
    if(!inst_found)
    {
        printf("Nothing found\n");
        return;
    }

    char name[strlen(final_inst.inst_name)];
    to_lowercase(final_inst.inst_name, name);

    printf("%08x: %s", offset, name);
    if(strcmp(name, "ebreak"))
    {
        printf("\t\tx%d, x%d, %d\t// 0x%x", rd, rs1, imm, imm);
    }
}

void decode_S(uint32_t offset, uint32_t word, instruction *insts_S, int size)
{
    // int imm_1_array[5];
    // slice_ints(bits, imm_1_array, 7, 12);
    // uint8_t imm_1 = array_to_int(imm_1_array, 5);
    uint8_t imm_1 = (word >> 7) & 0x1f;

    // int funct3_array[3];
    // slice_ints(bits, funct3_array, 12, 15);
    // uint8_t funct3 = array_to_int(funct3_array, 3);
    uint8_t funct3 = (word >> 12) & 0xef;

    // int rs1_array[5];
    // slice_ints(bits, rs1_array, 15, 20);
    // uint8_t rs1 = array_to_int(rs1_array, 5);
    uint8_t rs1 = (word >> 15) & 0x1f;
    
    // int rs2_array[5];
    // slice_ints(bits, rs2_array, 20, 25);
    // uint8_t rs2 = array_to_int(rs2_array, 5);
    uint8_t rs2 = (word >> 20) & 0x1f;

    // int imm_2_array[7];
    // slice_ints(bits, imm_2_array, 25, 32);
    // uint8_t imm_2 = array_to_int(imm_2_array, 7);
    uint8_t imm_2 = (word >> 25) & 0x7f;

    uint16_t imm = (imm_2 << 5) | imm_1;

    instruction final_inst;
    bool inst_found = false;

    if (size == 1)
    {
        final_inst = insts_S[0];
        inst_found = true;
    }

    instruction f_f3[size];
    if((size = filter(insts_S, size, f_f3, FUNCT_3, funct3)) == 1 && !inst_found)
    {
        final_inst = f_f3[0];
        inst_found = true;
    }

    char name[strlen(final_inst.inst_name)];
    to_lowercase(final_inst.inst_name, name);

    printf("%08x: %s\t\tx%d, x%d, %d\t// 0x%x", offset, name, rs1, rs2, imm, imm);
}

void decode_U(uint32_t offset, uint32_t word, instruction *insts_U, int size)
{
    // int rd_array[5];
    // slice_ints(bits, rd_array, 7, 12);
    // uint8_t rd = array_to_int(rd_array, 5);
    uint8_t rd = (word >> 7) & 0x1f;

    // int imm_array[19];
    // slice_ints(bits, imm_array, 12, 31);
    // uint32_t imm = array_to_int(imm_array, 19);
    uint32_t imm = (word >> 12) && 0x7ffff;

    char name[strlen(insts_U->inst_name)];
    to_lowercase(insts_U->inst_name, name);

    printf("%08x: %s\t\tx%d, %d\t// 0x%x", offset, name, rd, imm, imm);
}

void decode_S_B(uint32_t offset, uint32_t word, instruction *insts_S, int size)
{
    uint8_t imm_1 = (word >> 7) & 0x1;
    uint8_t imm_2 = (word >> 8) & 0xf;
    uint8_t funct3 = (word >> 12) & 0x3;
    uint8_t rs1 = (word >> 15) & 0x1f;
    uint8_t rs2 = (word >> 20) & 0x1f;
    uint8_t imm_3 = (word >> 25) & 0x2f;
    uint8_t imm_4 = (word >> 31) & 0x1;
    uint16_t imm = (imm_4 << 11) | (imm_3 << 5) | (imm_2 << 1) | imm_1;

    instruction final_inst;
    bool inst_found = false;

    if (size == 1)
    {
        final_inst = insts_S[0];
        inst_found = true;
    }

    instruction f_f3[size];
    if((size = filter(insts_S, size, f_f3, FUNCT_3, funct3)) == 1 && !inst_found)
    {
        final_inst = f_f3[0];
        inst_found = true;
    }

    char name[strlen(final_inst.inst_name)];
    to_lowercase(final_inst.inst_name, name);

    printf("%08x: %s\t\tx%d, x%d, %d\t// 0x%x", offset, name, rs1, rs2, imm, imm);
}

void decode_U_J(uint32_t offset, uint32_t word, instruction *insts_U, int size)
{
    uint8_t rd = (word >> 7) & 0x1f;

    // Extraction des différents fragments de l'immédiat
    uint32_t imm20 = (word >> 31) & 0x1;    // bit [31]
    uint32_t imm10_1 = (word >> 21) & 0x3FF; // bits [30:21]
    uint32_t imm11 = (word >> 20) & 0x1;    // bit [20]
    uint32_t imm19_12 = (word >> 12) & 0xFF; // bits [19:12]
    
    // Reconstruction du décalage immédiat signé (21 bits)
    int32_t imm = (imm20 << 20) | (imm19_12 << 12) | (imm11 << 11) | (imm10_1 << 1);

    char name[strlen(insts_U->inst_name)];
    to_lowercase(insts_U->inst_name, name);

    printf("%08x: %s\t\tx%d, %d\t// 0x%x", offset, name, rd, imm, imm);
}

void to_lowercase(char *string, char *lowercase)
{
    for(int i = 0; i <= strlen(string); i++)
    {
        lowercase[i] = string[i] + 32;
    }
    lowercase[strlen(string)] = '\0';
}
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
void decode_R(uint32_t offset, int *bits, int *opcode, instruction *insts_R, int size);
void decode_I(uint32_t offset, int *bits, int *opcode, instruction *insts_I, int size);
void decode_S(uint32_t offset, int *bits, int *opcode, instruction *insts_S, int size);
void decode_U(uint32_t offset, int *bits, int *opcode, instruction *insts_U, int size);
void decode_S_B(uint32_t offset, int *bits, int *opcode, instruction *insts_S, int size);
void decode_U_J(uint32_t offset, int *bits, int *opcode, instruction *insts_U, int size);
void to_lowercase(char *string, char *lowercase);



#define DESC "Un décodeur d'instruction RISC-V RV32I\n\
Utilisation: decode_riscv [OPTIONS] FICHIER_BIN\n\
Arguments:\n\
\tFICHIER_BIN Un fichier au format binaire contenant les instructions à décoder\n\
Options:\n\
\t-h Affiche ce message d'aide\n"

enum filters
{
    OPCODE = 0,
    FUNCT_3 = 1,
    FUNCT_7 = 2,
};

#define SIZE_INSTS 38
struct instruction insts[] = {
    {"BEQ", "BRANCH", 0b1100011, "S_B", 0b000}, // 0
    {"BNE", "BRANCH", 0b1100011, "S_B", 0b001},
    {"BLT", "BRANCH", 0b1100011, "S_B", 0b100},
    {"BGE", "BRANCH", 0b1100011, "S_B", 0b101},
    {"BLTU", "BRANCH", 0b1100011, "S_B", 0b110},
    {"BGEU", "BRANCH", 0b1100011, "S_B", 0b111},
    {"LB", "LOAD", 0b0000011, "I", 0b000}, // 6
    {"LH", "LOAD", 0b0000011, "I", 0b001},
    {"LW", "LOAD", 0b0000011, "I", 0b010},
    {"LBU", "LOAD", 0b0000011, "I", 0b100},
    {"LHU", "LOAD", 0b0000011, "I", 0b101},
    {"FENCE", "MISC-MEM", 0b0001111, "I", 0b000}, // 11
    {"ADDI", "OP-IMM", 0b0010011, "I", 0b010},    // 12
    {"SLTIU", "OP-IMM", 0b0010011, "I", 0b000},
    {"SLTI", "OP-IMM", 0b0010011, "I", 0b011},
    {"XORI", "OP-IMM", 0b0010011, "I", 0b100},
    {"ORI", "OP-IMM", 0b0010011, "I", 0b110},
    {"ANDI", "OP-IMM", 0b0010011, "I", 0b111},
    {"SLLI", "OP-IMM", 0b0010011, "I", 0b001},
    {"SRLI", "OP-IMM", 0b0010011, "I", 0b101, 0b0000000},
    {"SRAI", "OP-IMM", 0b0010011, "I", 0b101, 0b0100000},
    {"JALR", "JALR", 0b1100111, "I"},                // 21
    {"JAL", "JAL", 0b1101111, "U_J"},                // 22
    {"ADD", "OP", 0b0110011, "R", 0b000, 0b0000000}, // 23
    {"SUB", "OP", 0b0110011, "R", 0b000, 0b0100000},
    {"SLL", "OP", 0b0110011, "R", 0b001},
    {"SLT", "OP", 0b0110011, "R", 0b010},
    {"SLTU", "OP", 0b0110011, "R", 0b011},
    {"XOR", "OP", 0b0110011, "R", 0b100},
    {"SRL", "OP", 0b0110011, "R", 0b101, 0b0000000},
    {"SRA", "OP", 0b0110011, "R", 0b101, 0b0100000},
    {"OR", "OP", 0b0110011, "R", 0b110},
    {"AND", "OP", 0b0110011, "R", 0b111},
    {"SB", "STORE", 0b0100011, "S", 0b000}, // 33
    {"SH", "STORE", 0b0100011, "S", 0b001},
    {"SW", "STORE", 0b0100011, "S", 0b010},
    {"AUIPC", "AUIPC", 0b0010111, "U"}, // 36
    {"LUI", "LUI", 0b0110111, "U"},     // 37
};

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
        return -1;
    }
    const char *arg = argv[1];
    if (arg[0] == '-')
    {
        if (strcmp("-h", arg) == 0 || strcmp("--help", arg) == 0)
        {
            printf(DESC);
            return 0;
        }
        else
        {
            printf("error : invalid parameter \"%s\".\n", arg);
            printf(DESC);
            return -1;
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

    return 0;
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
        perror("error_opening_file");
        return -1;
    }
    printf("offset,valeur,opcode,encoding\n");
    uint32_t word;
    uint32_t offset = 0;
    while (fread(&word, sizeof(uint32_t), 1, file) == 1)
    {
        read_32b(word, offset);
        offset += 4;
    }
    fclose(file);
    return 0;
}

int read_32b(const uint32_t word, uint32_t offset)
{
    // word to bits array
    int bits[32] = {0};
    uint32_t_to_array(word, bits);
    // get opcode
    int opcode[7];
    slice_ints(bits, opcode, 0, 7);
    int opcode_val = array_to_int(opcode, 7);

    // get instructions list by opcode
    instruction filtered_insts[SIZE_INSTS];
    int size = filter(insts, SIZE_INSTS, filtered_insts, OPCODE, opcode_val);


    if (!size)
    {
        printf("invalid instruction for opcode %02x", (uint8_t) opcode_val);
    }
    else
    {
        char *et = filtered_insts[0].encoding_type;
        if (strcmp(et,"R") == 0)
        {
            decode_R(offset, bits, opcode, filtered_insts, size);
        }
        else if (strcmp(et,"I") == 0)
        {
            decode_I(offset, bits, opcode, filtered_insts, size);
        }
        else if (strcmp(et,"S") == 0)
        {
            decode_S(offset, bits, opcode, filtered_insts, size);
        }
        else if (strcmp(et,"U") == 0)
        {
            decode_U(offset, bits, opcode, filtered_insts, size);
        }
        else if (strcmp(et,"S_B") == 0)
        {
            decode_S_B(offset, bits, opcode, filtered_insts, size);
        }
        else if (strcmp(et,"U_J") == 0)
        {
            decode_U_J(offset, bits, opcode, filtered_insts, size);
        }
    }
    printf("\n");
    return 0;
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

void decode_R(uint32_t offset, int *bits, int *opcode, instruction *insts_R, int size)
{
    int rd_array[5];
    slice_ints(bits, rd_array, 7, 12);
    uint8_t rd = array_to_int(rd_array, 5);

    int funct3_array[3];
    slice_ints(bits, funct3_array, 12, 15);
    uint8_t funct3 = array_to_int(funct3_array, 3);

    int rs1_array[5];
    slice_ints(bits, rs1_array, 15, 20);
    uint8_t rs1 = array_to_int(rs1_array, 5);

    int rs2_array[5];
    slice_ints(bits, rs2_array, 20, 25);
    uint8_t rs2 = array_to_int(rs2_array, 5);

    int funct7_array[7];
    slice_ints(bits, funct7_array, 25, 32);
    uint8_t funct7 = array_to_int(funct7_array, 7);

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

void decode_I(uint32_t offset, int *bits, int *opcode, instruction *insts_I, int size)
{
    int rd_array[5];
    slice_ints(bits, rd_array, 7, 12);
    uint8_t rd = array_to_int(rd_array, 5);

    int funct3_array[3];
    slice_ints(bits, funct3_array, 12, 15);
    uint8_t funct3 = array_to_int(funct3_array, 3);

    int rs1_array[5];
    slice_ints(bits, rs1_array, 15, 20);
    uint8_t rs1 = array_to_int(rs1_array, 5);

    int imm_array[5];
    slice_ints(bits, imm_array, 20, 31);
    uint8_t imm = array_to_int(imm_array, 11);

    instruction final_inst;
    bool inst_found = false;

    if (size == 1)
    {
        final_inst = insts_I[0];
        inst_found = true;
    }

    instruction f_f3[size];
    if((size = filter(insts_I, size, f_f3, FUNCT_3, funct3)) == 1 && !inst_found)
    {
        final_inst = f_f3[0];
        inst_found = true;
    }
    
    if(!inst_found)
    {
        printf("Nothing found\n");
        return;
    }

    char name[strlen(final_inst.inst_name)];
    to_lowercase(final_inst.inst_name, name);

    printf("%08x: %s\t\tx%d, x%d, %d", offset, name, rd, rs1, imm);
}

void decode_S(uint32_t offset, int *bits, int *opcode, instruction *insts_S, int size)
{
    int imm_1_array[5];
    slice_ints(bits, imm_1_array, 7, 12);
    uint8_t imm_1 = array_to_int(imm_1_array, 5);

    int funct3_array[3];
    slice_ints(bits, funct3_array, 12, 15);
    uint8_t funct3 = array_to_int(funct3_array, 3);

    int rs1_array[5];
    slice_ints(bits, rs1_array, 15, 20);
    uint8_t rs1 = array_to_int(rs1_array, 5);

    int rs2_array[5];
    slice_ints(bits, rs2_array, 20, 25);
    uint8_t rs2 = array_to_int(rs2_array, 5);

    int imm_2_array[7];
    slice_ints(bits, imm_2_array, 25, 32);
    uint8_t imm_2 = array_to_int(imm_2_array, 7);

    uint16_t imm = imm_2 << 5 | imm_1;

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

    printf("%08x: %s\t\tx%d, x%d, %d", offset, name, rs1, rs2, imm);
}

void decode_U(uint32_t offset, int *bits, int *opcode, instruction *insts_U, int size)
{
    int rd_array[5];
    slice_ints(bits, rd_array, 7, 12);
    uint8_t rd = array_to_int(rd_array, 5);

    int imm_array[19];
    slice_ints(bits, imm_array, 12, 31);
    uint32_t imm = array_to_int(imm_array, 19);

    char name[strlen(insts_U->inst_name)];
    to_lowercase(insts_U->inst_name, name);

    printf("%08x: %s\t\tx%d, %d", offset, name, rd, imm);
}

void decode_S_B(uint32_t offset, int *bits, int *opcode, instruction *insts_S, int size)
{
    int imm_1_array[1];
    slice_ints(bits, imm_1_array, 7, 8);
    uint8_t imm_1 = array_to_int(imm_1_array, 1);

    int imm_2_array[4];
    slice_ints(bits, imm_2_array, 8, 12);
    uint8_t imm_2 = array_to_int(imm_2_array, 4);

    int funct3_array[3];
    slice_ints(bits, funct3_array, 12, 15);
    uint8_t funct3 = array_to_int(funct3_array, 3);

    int rs1_array[5];
    slice_ints(bits, rs1_array, 15, 20);
    uint8_t rs1 = array_to_int(rs1_array, 5);

    int rs2_array[5];
    slice_ints(bits, rs2_array, 20, 25);
    uint8_t rs2 = array_to_int(rs2_array, 5);

    int imm_3_array[6];
    slice_ints(bits, imm_3_array, 25, 31);
    uint8_t imm_3 = array_to_int(imm_3_array, 6);

    int imm_4_array[1];
    slice_ints(bits, imm_4_array, 31, 32);
    uint8_t imm_4 = array_to_int(imm_4_array, 1);
    
    uint16_t imm = imm_4 << 11 | imm_3 << 5 | imm_2 << 1 | imm_1;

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

    printf("%08x: %s\t\tx%d, x%d, %d", offset, name, rs1, rs2, imm);
}

void decode_U_J(uint32_t offset, int *bits, int *opcode, instruction *insts_U, int size)
{
    int imm_1_array[8];
    slice_ints(bits, imm_1_array, 12, 20);
    uint32_t imm_1 = array_to_int(imm_1_array, 8);

    int imm_2_array[1];
    slice_ints(bits, imm_2_array, 20, 21);
    uint32_t imm_2 = array_to_int(imm_2_array, 1);
    
    int imm_3_array[10];
    slice_ints(bits, imm_3_array, 21, 31);
    uint32_t imm_3 = array_to_int(imm_3_array, 10);

    int imm_4_array[1];
    slice_ints(bits, imm_4_array, 31, 32);
    uint32_t imm_4 = array_to_int(imm_4_array, 1);

    uint32_t imm = imm_4 << 24 | imm_3 << 14 | imm_2 << 5 | imm_1;

    char name[strlen(insts_U->inst_name)];
    to_lowercase(insts_U->inst_name, name);

    printf("%08x: %s\t\t%d", offset, name, imm);
}

void uint32_t_to_array(uint32_t word, int bits[])
{
    uint32_t u = word;
    int id = 0;
    while (u > 0)
    {
        bits[id++] = u % 2;
        u = u / 2;
    }
}

int array_to_int(int *bits, int size)
{
    int result = 0;
    int id = 0;
    int m = 1;
    while (id < size)
    {
        result += bits[id++] ? m : 0;
        m *= 2;
    }
    return result;
}

void print_bits(int bits[], int size)
{
    for (int i = size - 1; i >= 0; i--)
    {
        printf("%d", bits[i]);
    }
    printf("\n");
}

int slice_instructions(instruction *src, instruction *dest, int start, int end)
{
    for (int i = start; i < end; i++)
    {
        dest[i - start] = src[i];
    }
    return end - start;
}

int slice_ints(int *src, int *dest, int start, int end)
{
    for (int i = start; i < end; i++)
    {
        dest[i - start] = src[i];
    }
    return end - start;
}

void to_lowercase(char *string, char *lowercase)
{
    for(int i = 0; i <= strlen(string); i++)
    {
        lowercase[i] = string[i] + 32;
    }
    lowercase[strlen(string)] = '\0';
}
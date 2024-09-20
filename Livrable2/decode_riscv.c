#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include <math.h>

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
int filter_instructions_by_opcode(instruction *inst, uint8_t opcode);
int filter_instructions_by_attribute(instruction *src, int size_src, instruction *dest, int filter, uint8_t val);
int slice_instructions(instruction *src, instruction *dest, int start, int end);
int slice_ints(int *src, int *dest, int start, int end);
void decode_R(int *bits, int *opcode, instruction *insts_R, int size_insts_R);
void decode_I(int *bits, int *opcode, instruction *insts_I, int size_insts_I);
void decode_S(int *bits, int *opcode, instruction *insts_S, int size_insts_S);
void decode_U(int *bits, int *opcode, instruction *insts_U, int size_insts_U);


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
    printf("inst_name: %s\topcode_name: %s\topcode_val: %02x\tencoding_type: %s\tfunct3: %02x\tfunct7: %02x\n",
           inst.inst_name,
           inst.opcode_name,
           inst.opcode_val,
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
    int size = filter_instructions_by_attribute(insts, SIZE_INSTS, filtered_insts, OPCODE, opcode_val);


    printf("%08x,%08x,%02x\n", offset, word, opcode_val);
    if (!size)
    {
        printf("invalid instruction for opcode %02x\n", (uint8_t) opcode_val);
    }
    else if (size == 1)
    {
        print_instruction(filtered_insts[0]);
        char *et = filtered_insts[0].encoding_type;
        
    }
    else
    {
        
        for (int i = 0; i < size; i++)
        {
            print_instruction(filtered_insts[i]);
        }
        
        char *et = filtered_insts[0].encoding_type;
        if (strcmp(et,"R") == 0)
        {
            decode_R(bits, opcode, filtered_insts, size);
        }
        else if (strcmp(et,"I") == 0)
        {
            decode_I(bits, opcode, filtered_insts, size);
        }
    }

    
    printf("\n");
    return 0;
}

int filter_instructions_by_opcode(instruction *dest, uint8_t opcode)
{
    switch (opcode)
    {
        case BRANCH: return slice_instructions(insts, dest, 0, 6);
        case LOAD: return slice_instructions(insts, dest, 6, 11);
        case MISC_MEM: return slice_instructions(insts, dest, 11, 12);
        case OP_IMM: return slice_instructions(insts, dest, 12, 21);
        case JALR: return slice_instructions(insts, dest, 21, 22);
        case JAL: return slice_instructions(insts, dest, 22, 23);
        case OP: return slice_instructions(insts, dest, 23, 33);
        case STORE: return slice_instructions(insts, dest, 33, 36);
        case AUIPC: return slice_instructions(insts, dest, 36, 37);
        case LUI: return slice_instructions(insts, dest, 37, 38);
        default: return 0;
    }
}

int filter_instructions_by_attribute(instruction *src, int size_src, instruction *dest, int filter, uint8_t val)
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

void decode_R(int *bits, int *opcode, instruction *insts_R, int size_insts_R)
{
    printf("DECODE_R :\n");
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

    printf("funct3: %02d, funct7: %02x\n", funct3, funct7);
    printf("real one :\n");

    if (size_insts_R == 1)
    {
        print_instruction(insts_R[0]);
        return;
    }
    instruction funct3_filtered[size_insts_R];
    size_insts_R = filter_instructions_by_attribute(insts_R, size_insts_R, funct3_filtered, FUNCT_3, funct3);
    printf("size: %d\n", size_insts_R);
    if(size_insts_R == 1)
    {
        print_instruction(funct3_filtered[0]);
        return;
    }
    instruction funct7_filtered[size_insts_R];
    size_insts_R = filter_instructions_by_attribute(insts_R, size_insts_R, funct7_filtered, FUNCT_7, funct7);
    printf("size: %d\n", size_insts_R);
    if(size_insts_R == 1)
    {
        print_instruction(funct7_filtered[0]);
        return;
    }
}

void decode_I(int *bits, int *opcode, instruction *insts_I, int size_insts_I)
{
    printf("DECODE_I :\n");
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

    printf("funct3: %02d\n", funct3);
    printf("real one :\n");

    if (size_insts_I == 1)
    {
        print_instruction(insts_I[0]);
        return;
    }
    instruction funct3_filtered[size_insts_I];
    size_insts_I = filter_instructions_by_attribute(insts_I, size_insts_I, funct3_filtered, FUNCT_3, funct3);
    if(size_insts_I == 1)
    {
        print_instruction(funct3_filtered[0]);
        return;
    }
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
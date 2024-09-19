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
void filter_instructions_by_opcode(instruction *inst, uint8_t opcode);

#define DESC "Un décodeur d'instruction RISC-V RV32I\n\
Utilisation: decode_riscv [OPTIONS] FICHIER_BIN\n\
Arguments:\n\
\tFICHIER_BIN Un fichier au format binaire contenant les instructions à décoder\n\
Options:\n\
\t-h Affiche ce message d'aide\n"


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
    {"ADDI", "OP-IMM", 0b0010011, "I", 0b010},
    {"SLTIU", "OP-IMM", 0b0010011, "I", 0b000},
    {"SLTI", "OP-IMM", 0b0010011, "I", 0b011},
    {"XORI", "OP-IMM", 0b0010011, "I", 0b100},
    {"ORI", "OP-IMM", 0b0010011, "I", 0b110},
    {"ANDI", "OP-IMM", 0b0010011, "I", 0b111},
    {"SLLI", "OP-IMM", 0b0010011, "I", 0b001},
    {"SRLI", "OP-IMM", 0b0010011, "I", 0b101, 0b0000000},
    {"SRAI", "OP-IMM", 0b0010011, "I", 0b101, 0b0100000},
    {"JALR", "JALR", 0b1100111, "I"},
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
    {"SB", "STORE", 0b0100011, "S",	0b000},
    {"SH", "STORE", 0b0100011, "S",	0b001},
    {"SW", "STORE", 0b0100011, "S",	0b010},
    {"AUIPC", "AUIPC", 0b0010111, "U"},
    {"LUI", "LUI", 0b0110111, "U"},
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
    int bits[32] = {0};
    uint32_t_to_array(word, bits);
    int opcode[7];
    memcpy(opcode, &bits[0], 7 * sizeof(*bits));
    int opcode_val = array_to_int(opcode, 7);
    
    instruction filtered_inst[10];
    filter_instructions_by_opcode(filtered_inst, opcode_val);

    //printf("%02x\n", opcode_val);
    
    printf("%08x,%08x,%02x\n", offset, word, opcode_val);
    int size = sizeof(filtered_inst) / sizeof(filtered_inst[0]);
    for(int i = 0; i < size; i++)
    {
        print_instruction(filtered_inst[i]);
    }
    return 0;
}

void filter_instructions_by_opcode(instruction *dest, uint8_t opcode)
{
    switch(opcode)
    {
        case 0b1100011 :
            memcpy(dest, &insts[0], 6 * sizeof(*insts));
            break;
        case 0b0000011 :
            memcpy(dest, &insts[6], 5 * sizeof(*insts));
            break;
        case 0b0001111 :
            break;
            memcpy(dest, &insts[11], 1 * sizeof(*insts));
        case 0b0010011 :
            break;
            memcpy(dest, &insts[12], 9 * sizeof(*insts));
        case 0b1100111 :
            break;
            memcpy(dest, &insts[21], 1 * sizeof(*insts));
        case 0b1101111 :
            break;
            memcpy(dest, &insts[22], 1 * sizeof(*insts));
        case 0b0110011 :
            break;
            memcpy(dest, &insts[23], 10 * sizeof(*insts));
        case 0b0100011 :
            break;
            memcpy(dest, &insts[34], 3 * sizeof(*insts));
        case 0b0010111 :
            break;
            memcpy(dest, &insts[37], 1 * sizeof(*insts));
        case 0b0110111 :
            break;
            memcpy(dest, &insts[38], 1 * sizeof(*insts));
        default:
            break;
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
#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include <math.h>

int decode_riscv(const char *binary_file);
int read_32b(const uint32_t word, uint32_t offset);
void uint32_t_to_array(uint32_t word, int bits[]);
int array_to_int(int *bits, int size);
void print_bits(int bits[], int size);

#define DESC "Un décodeur d'instruction RISC-V RV32I\n\
Utilisation: decode_riscv [OPTIONS] FICHIER_BIN\n\
Arguments:\n\
\tFICHIER_BIN Un fichier au format binaire contenant les instructions à décoder\n\
Options:\n\
\t-h Affiche ce message d'aide\n"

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

char *const inst_encode[] = {
    [BRANCH] = "S_B",
    [JALR] = "I",
    [LOAD] = "I",
    [MISC_MEM] = "I",
    [OP_IMM] = "I",
    [SYSTEM] = "I",
    [JAL] = "U_J",
    [OP] = "R",
    [STORE] = "S",
    [AUIPC] = "U",
    [LUI] = "U"};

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
}

int decode_riscv(const char *binary_file_name)
{
    FILE *file = fopen(binary_file_name, "rb");
    if (file == NULL)
    {
        perror("error_opening_file");
        return EXIT_FAILURE;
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
    return EXIT_SUCCESS;
}

int read_32b(const uint32_t word, uint32_t offset)
{
    int bits[32] = {0};
    uint32_t_to_array(word, bits);
    int opcode[7];
    memcpy(opcode, &bits[0], 7 * sizeof(*bits));
    int opcode_val = array_to_int(opcode, 7);
    char *inst = NULL;
    char *encoding = NULL;
    switch (opcode_val)
    {
    case BRANCH:
        inst = "BRANCH";
        encoding = inst_encode[BRANCH];
        break;
    case JALR:
        inst = "JALR";
        encoding = inst_encode[JALR];
        break;
    case LOAD:
        inst = "LOAD";
        encoding = inst_encode[LOAD];
        break;
    case MISC_MEM:
        inst = "MISC_MEM";
        encoding = inst_encode[MISC_MEM];
        break;
    case OP_IMM:
        inst = "OP_IMM";
        encoding = inst_encode[OP_IMM];
        break;
    case SYSTEM:
        inst = "SYSTEM";
        encoding = inst_encode[SYSTEM];
        break;
    case JAL:
        inst = "JAL";
        encoding = inst_encode[JAL];
        break;
    case OP:
        inst = "OP";
        encoding = inst_encode[OP];
        break;
    case STORE:
        inst = "STORE";
        encoding = inst_encode[STORE];
        break;
    case AUIPC:
        inst = "AUIPC";
        encoding = inst_encode[AUIPC];
        break;
    case LUI:
        inst = "LUI";
        encoding = inst_encode[LUI];
        break;
    default:
        inst = "invalide";
        break;
    }

    
    printf("%08x,%08x,%s,%s\n", offset, word, inst, encoding);
    return EXIT_SUCCESS;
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
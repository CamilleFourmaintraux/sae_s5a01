#include <stdio.h>
#include <stdint.h>
#include <fcntl.h>
#include <stdlib.h>

typedef struct riscv_cpu
{
    uint32_t regs[32];
    uint32_t pc;
} riscv_cpu;

#include "instructions.c"
#include "decode_R.c"
#include "decode_I.c"
#include "decode_S.c"
#include "decode_U.c"
#include "decode_S_B.c"
#include "decode_U_J.c"

int decode_riscv(const char *binary_file);
int read_32b(const uint32_t word, uint32_t offset);
void emu_loop(struct riscv_cpu *state, char *memoire);

#define DESC "Un décodeur d'instruction RISC-V RV32I\n\
Utilisation: decode_riscv [OPTIONS] FICHIER_BIN\n\
Arguments:\n\
\tFICHIER_BIN Un fichier au format binaire contenant les instructions à décoder\n\
Options:\n\
\t--help -h Affiche ce message d'aide\n"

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
    return 0;
}

int decode_riscv(const char *binary_file_name)
{
    FILE *file = fopen(binary_file_name, "rb");
    if (file == NULL)
    {
        perror("error_opening_file");
        return -1;
    }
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
    uint8_t opcode_val = word & 0x7f;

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
            execute_R(offset, word, filtered_insts, size);
        }
        else if (strcmp(et,"I") == 0)
        {
            execute_I(offset, word, filtered_insts, size);
        }
        else if (strcmp(et,"S") == 0)
        {
            execute_S(offset, word, filtered_insts, size);
        }
        else if (strcmp(et,"U") == 0)
        {
            execute_U(offset, word, filtered_insts, size);
        }
        else if (strcmp(et,"S_B") == 0)
        {
            execute_S_B(offset, word, filtered_insts, size);
        }
        else if (strcmp(et,"U_J") == 0)
        {
            execute_U_J(offset, word, filtered_insts, size);
        }
    }
    printf("\n");
    return 0;
}

void emu_loop(struct riscv_cpu *state, char *memoire) {
    // boucle infinie
    for (;;) {
        uint32_t instruction_ptr = (uint32_t *) &memoire[state->pc];
        uint32_t instruction = *instruction_ptr;
        // en fonction de l'instruction, execute mets à jour state->pc pour pointer vers
        // l'instruction suivante
        execute(instruction, state, memoire);
    }
}
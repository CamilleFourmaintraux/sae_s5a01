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

int execute_riscv(const char *binary_file, int reset_addr, int memory_size);
int read_32b(const uint32_t word);
void emu_loop(struct riscv_cpu *state, char *memoire);

#define DESC "Un décodeur d'instruction RISC-V RV32I\n\
Utilisation: decode_riscv [OPTIONS] FICHIER_BIN ADRESSE_RESET [MEMOIRE]\n\
Arguments:\n\
\tFICHIER_BIN Un fichier au format binaire contenant les instructions à décoder\n\
\tADRESSE_RESET Une adresse mémoire dé départ pour l'exécution du programme\n\
\tMEMOIRE Taille de la mémoire (512 par défaut)\n\
Options:\n\
\t--help -h Affiche ce message d'aide\n"

#define DEFAULT_MEMORY_SIZE 512;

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
        const char *file = argv[1];
        const int reset_addr = argv[2][0];
        int memory_size = argc == 4 ? argv[3][0] : DEFAULT_MEMORY_SIZE;
        
        riscv_cpu *state = malloc(sizeof(riscv_cpu));
        state->pc = reset_addr;
        const char memory[memory_size * 1024];
        free(state);
    }
    return 0;
}

int execute_riscv(const char *binary_file_name, int reset_addr, int memory_size)
{
    FILE *file = fopen(binary_file_name, "rb");
    if (file == NULL)
    {
        perror("error_opening_file");
        return -1;
    }
    uint32_t word;
    while (fread(&word, sizeof(uint32_t), 1, file) == 1)
    {
        read_32b(word);
    }
    fclose(file);
    return 0;
}

int read_32b(const uint32_t word)
{
    uint8_t opcode_val = word & 0x7f;
    uint32_t offset = 0x05;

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
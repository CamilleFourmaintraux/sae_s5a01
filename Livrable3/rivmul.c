#include <stdio.h>
#include <stdint.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdbool.h>
#include <regex.h>
#include <assert.h>
#include <string.h>

typedef struct riscv_cpu
{
    uint32_t regs[32];
    uint32_t pc;
} riscv_cpu;

bool debug_mode = false;

#include "instructions.c"
#include "decode_R.c"
#include "decode_I.c"
#include "decode_S.c"
#include "decode_U.c"
#include "decode_S_B.c"
#include "decode_U_J.c"

int init_memory(char *memory, const char *binary_file, int size, int *program_size);
int display(int offset, const uint32_t word);
int execute(int offset, const uint32_t word, riscv_cpu *state, char *memory);
void emu_loop(struct riscv_cpu *state, char *memory, int memory_size);
char **str_split(char *a_str, const char a_delim);

#define DESC "Un décodeur d'instruction RISC-V RV32I\n\
Utilisation: decode_riscv [OPTIONS] FICHIER_BIN ADRESSE_RESET [MEMOIRE]\n\
Arguments:\n\
\tFICHIER_BIN Un fichier au format binaire contenant les instructions à décoder\n\
\tADRESSE_RESET Une adresse mémoire dé départ pour l'exécution du programme\n\
\tMEMOIRE Taille de la mémoire (512 par défaut)\n\
Options:\n\
\t--help -h Affiche ce message d'aide\n"

#define DEFAULT_MEMORY_SIZE 512;

int reset_addr = 0;

int main(int argc, char const *argv[])
{
    /* if (argc < 2)
    {
        printf("error: invalid parameter.\n");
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
            printf("error: invalid parameter \"%s\".\n", arg);
            printf(DESC);
            return -1;
        }
    }
    else if (argc >= 3 && argc <= 4)
    {
        const char *file = argv[1];
        reset_addr = strtol(argv[2], NULL, 16);
        int memory_size = argc == 4 ? argv[3][0] : DEFAULT_MEMORY_SIZE;
        memory_size *= 1024;

        riscv_cpu *state = malloc(sizeof(riscv_cpu));
        state->pc = reset_addr;
        char memory[memory_size];
        int program_size;
        if (init_memory(memory, file, memory_size, &program_size) != 0)
        {
            perror("error: not enough memory.");
            return 1;
        }
        
        emu_loop(state, memory, memory_size);
        free(state);
    } */

    char file[256];

    int memory_size = DEFAULT_MEMORY_SIZE;

    for(int i = 1; i < argc; i++) {
        const char *arg = argv[i];
        if (!strcmp(arg, "-h") || !strcmp(arg, "--help")) // Handling help option
        {
            printf("HAHA\n");
            printf(DESC);
            return 0;
        }
        else if (!strcmp(arg, "-r") || !strcmp(arg, "--reset-index")) // Handling reset index option
        {
            if (i+1 >= argc)
            {
                perror("error: hex value required for the option '-r, --reset-index'");
                return 1;
            }
            const char *reset_addr_arg = argv[i+1];
            if (reset_addr_arg[0] == '0' && reset_addr_arg[1] == 'x' && strlen(reset_addr_arg) >= 1)
            {
                reset_addr = strtol(reset_addr_arg, NULL, 16);
                i++;
            }
            else
            {
                perror("error: option '-r, --reset-index' require a hex value (0xNNNN)");
                return 1;
            }
        }
        else if (!strcmp(arg, "-i") || !strcmp(arg, "--interactive")) // handling interactive option
        {
            debug_mode = true;
        }
        else if (!strcmp(arg, "-m") || !strcmp(arg, "--memory-size")) // handling memory size option
        {
            if (i+1 >= argc)
            {
                perror("error: integer value required for the option '-m, --memory-size'");
                return 1;
            }
            const char *memory_size_arg = argv[i+1];
            memory_size = strtol(memory_size_arg, NULL, 16);
            if (memory_size <= 0)
            {
                perror("error: option '-m, --memory-size' require a positive non zero integer value");
                return 1;
            }
            i++;
        }
        else if (arg[0] != '-')
        {
            strcpy(file, arg);
            file[256] = '\0';
        }
        else
        {
            printf("error: option %s does not exists", arg);
            printf(DESC);
            return 1;
        }
    }

    if(!strcmp(file, ""))
    {
        perror("error: no binary file provided.");
        printf(DESC);
        return 1;
    }
    
    // Setting up memory and CPU.
    memory_size *= 1024;
    char memory[memory_size];
    int program_size;
    if (init_memory(memory, file, memory_size, &program_size) != 0)
    {
        perror("error: not enough memory.");
        return 1;
    }
    riscv_cpu *state = malloc(sizeof(riscv_cpu));
    state->pc = reset_addr;
    for(int i = 0; i < 32; i++)
    {
        state->regs[i] = 0;
    }

    // Starting program execution
    emu_loop(state, memory, memory_size);

    
    free(state);
    return 0;
}

int init_memory(char *memory, const char *binary_file, int size, int *program_size)
{
    FILE *file = fopen(binary_file, "rb");
    if (file == NULL)
    {
        perror("error_opening_file");
        fclose(file);
        return -1;
    }
    uint32_t word;
    long i = 0;
    while (fread(&word, sizeof(uint32_t), 1, file) == 1)
    {
        if (i >= size)
        {
            fclose(file);
            perror("erreur : dépassement de la mémoire.");
            return -1;
        }
        memory[i] = word & 0xff;
        memory[i+1] = word >> 8 & 0xff;
        memory[i+2] = word >> 16 & 0xff;
        memory[i+3] = word >> 24 & 0xff;
        i += 4;
    }
    *program_size = i;
    fclose(file);
    return 0;
}

#define debug_mode_action_list "\
step : exécute l’instruction suivante ;\n\
x/COUNT ADDRESS : qui examine (affiche) COUNT octets, en hexadécimal, à partir de l’adresse ADDRESS ;\n\
reset : redémarre l’exécution du programme au début (i.e. affecte pc à la valeur de reset) ;\n\
continue : quitte le mode pas à pas et exécute la boucle d’émulation sans s’arrêter. Le retour en mode pas à pas s’effectue si l’instruction ebreak est exécutée ou si une erreur se produit ;\n\
exit : quitte l’émulateur.\n\n\
"

regex_t regex;
int reti;

void emu_loop(struct riscv_cpu *state, char *memory, int memory_size)
{
    reti = regcomp(&regex, "x/[A-fa-f0-9]+ 0x[A-fa-f0-9]+", REG_EXTENDED | REG_ICASE);
    if (reti)
    {
        printf("error: could not compile regex\n");
        return;
    }

    // boucle infinie
    for (;;)
    {
        state->regs[0] = 0;
        // Verifier si debug mode actif
        if (debug_mode)
        {
            // Si oui
            // afficher l'état du cpu
            printf("cpu state : ////////");
            for (int i = 0; i < 32; i++)
            {
                if(i % 4 == 0)
                {
                    printf("\n");
                }
                printf("x%d ", i);
                if(i < 10)
                {
                    printf(" ");
                }
                printf("= %08x\t", state->regs[i]);
            }
            printf("\n");

            // afficher l'instruction
            printf("pc: ");
            if (state->pc <= memory_size)
            {
                uint32_t word = (uint8_t)memory[state->pc] | 
                        (uint8_t)memory[state->pc+1] << 8 | 
                        (uint8_t)memory[state->pc+2] << 16 |
                        (uint8_t)memory[state->pc+3] << 24;

                display(state->pc, word);
            }
            else
            {
            printf("out of memory\n");

            }
            printf("////////////////////\n");

            printf("step-by-step(default=step): ");
            char user_input[30];

            fgets(user_input, 30, stdin);
            if ((strlen(user_input) > 0) && (user_input[strlen(user_input) - 1] == '\n'))
            {
                user_input[strlen(user_input) - 1] = '\0';
            }

            printf("\n");

            int match = regexec(&regex, user_input, 0, NULL, 0);

            if (strcmp(user_input, "step") == 0)
            {
                printf("executing next instruction ...\n");
            }
            else if (!match)
            {
                char **values = str_split(user_input, ' ');

                int size = (int)strtol(str_split(values[0], '/')[1], NULL, 10);
                int address = (int)strtol(values[1], NULL, 16);

                printf("displaying %d bytes at address 0x%x:\n", size, address);
                for(int i = 0; i < size; i++)
                {
                    printf("%02x ", (uint8_t) memory[address + i]);
                }
                printf("\n\n");
                continue;
            }
            else if (strcmp(user_input, "reset") == 0)
            {
                state->pc = reset_addr;
                continue;
            }
            else if (strcmp(user_input, "continue") == 0)
            {
                debug_mode = false;
            }
            else if (strcmp(user_input, "exit") == 0)
            {
                break;
            }
            else if (strcmp(user_input, "help") == 0)
            {
                printf(debug_mode_action_list);
                continue;
            }
        }

        // vérifier si pc est inclu dans memory
        // Si ce n'est pas le cas : message d'erreur et debug mode
        if (state->pc+3 >= memory_size)
        {
            printf("error: adress %02x out of memory\n", (uint8_t)state->pc);
            printf("going to step-by-step mode, type \"help\" to get the actions list\n\n");
            debug_mode = true;
            continue;
        }

        uint32_t word = (uint8_t)memory[state->pc] |
                        (uint8_t)memory[state->pc+1] << 8 | 
                        (uint8_t)memory[state->pc+2] << 16 |
                        (uint8_t)memory[state->pc+3] << 24;
        // en fonction de l'instruction, execute mets à jour state->pc pour pointer vers
        // l'instruction suivante
        execute(state->pc, word, state, memory);
    }
    regfree(&regex);
}

int display(int offset, const uint32_t word)
{
    uint8_t opcode_val = word & 0x7f;

    // get instructions list by opcode
    instruction filtered_insts[SIZE_INSTS];
    int size = filter(insts, SIZE_INSTS, filtered_insts, OPCODE, opcode_val);

    // vérifier si instruction existe
    if (!size)
    {
        // Si ce n'est pas le cas : message d'erreur et debug mode
        printf("display_error: Word at offset %02x with opcode is not an instruction\n", offset);
        return 1;
    }
    else
    {
        int error = 0;
        char *et = filtered_insts[0].encoding_type;
        if (strcmp(et, "R") == 0)
        {
            error = print_R(offset, word, filtered_insts, size);
        }
        else if (strcmp(et, "I") == 0)
        {
            error = print_I(offset, word, filtered_insts, size);
        }
        else if (strcmp(et, "S") == 0)
        {
            error = print_S(offset, word, filtered_insts, size);
        }
        else if (strcmp(et, "U") == 0)
        {
            error = print_U(offset, word, filtered_insts, size);
        }
        else if (strcmp(et, "S_B") == 0)
        {
            error = print_S_B(offset, word, filtered_insts, size);
        }
        else if (strcmp(et, "U_J") == 0)
        {
            error = print_U_J(offset, word, filtered_insts, size);
        }

        if (error)
        {
            // Si ce n'est pas le cas : message d'erreur et debug mode
            printf("display_error: Word at offset %02x is not an instruction\n", offset);
            return 1;
        }
    }
    return 0;
}

int execute(int offset, const uint32_t word, riscv_cpu *state, char *memory)
{
    uint8_t opcode_val = word & 0x7f;

    // get instructions list by opcode
    instruction filtered_insts[SIZE_INSTS];
    int size = filter(insts, SIZE_INSTS, filtered_insts, OPCODE, opcode_val);

    // vérifier si instruction existe
    if (!size)
    {
        // Si ce n'est pas le cas : message d'erreur et debug mode
        printf("execution_error: Word at offset %02x not an instruction\n", offset);
        printf("going to step-by-step mode, type \"help\" to get the actions list\n\n");
        debug_mode = true;
        state->pc += 4;
        return 1;
    }
    else
    {
        int error = 0;
        char *et = filtered_insts[0].encoding_type;
        if (strcmp(et, "R") == 0)
        {
            error = execute_R(offset, word, filtered_insts, size, state);
        }
        else if (strcmp(et, "I") == 0)
        {
            error = execute_I(offset, word, filtered_insts, size, state, memory);
        }
        else if (strcmp(et, "S") == 0)
        {
            error = execute_S(offset, word, filtered_insts, size, state, memory);
        }
        else if (strcmp(et, "U") == 0)
        {
            error = execute_U(offset, word, filtered_insts, size, state);
        }
        else if (strcmp(et, "S_B") == 0)
        {
            error = execute_S_B(offset, word, filtered_insts, size, state);
        }
        else if (strcmp(et, "U_J") == 0)
        {
            error = execute_U_J(offset, word, filtered_insts, size, state);
        }

        if (error)
        {
            // Si ce n'est pas le cas : message d'erreur et debug mode
            printf("execution_error: Word at offset %02x is not an instruction\n", offset);
            printf("going to step-by-step mode, type \"help\" to get the actions list\n\n");
            debug_mode = true;
            state->pc += 4;
            return 1;
        }
    }
    return 0;
}

char **str_split(char *a_str, const char a_delim)
{
    char **result = 0;
    size_t count = 0;
    char *tmp = a_str;
    char *last_comma = 0;
    char delim[2];
    delim[0] = a_delim;
    delim[1] = 0;

    /* Count how many elements will be extracted. */
    while (*tmp)
    {
        if (a_delim == *tmp)
        {
            count++;
            last_comma = tmp;
        }
        tmp++;
    }

    /* Add space for trailing token. */
    count += last_comma < (a_str + strlen(a_str) - 1);

    /* Add space for terminating null string so caller
       knows where the list of returned strings ends. */
    count++;

    result = malloc(sizeof(char *) * count);

    if (result)
    {
        size_t idx = 0;
        char *token = strtok(a_str, delim);

        while (token)
        {
            assert(idx < count);
            *(result + idx++) = strdup(token);
            token = strtok(0, delim);
        }
        assert(idx == count - 1);
        *(result + idx) = 0;
    }

    return result;
}
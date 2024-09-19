#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define OPCODE_LENGTH = 7
#define OUTPUT_NAME "output.csv"
#define UNKNOW_VALUE "UNKNOW"

//Structure contenant un type d'instruction et un type d'encodage pour la correspondance
typedef struct {
    const char *name;
    const char *encoding;
} Instruction;

//Initialisation des correspondance entre type d'instructions et type d'encodages
Instruction instructions[] = {
    {"BRANCH","S_B"},{"JARL","I"},{"LOAD","I"},{"MISC-MEM","I"},
    {"OP-IMM","I"},{"SYSTEM","I"},{"JAL","U_J"},{"OP","R"},
    {"STORE","S"},{"AUIPC","U"},{"LUI","U"}
};

//Extrait les 7 bits d'opcode d'un mot de 32bits
uint8_t get_opcode(uint32_t instruction){
    return instruction & 0x7F;
}

//Correspondances entre opcode (binaire sous format hexadécimal) et type d'instructions
const char* get_instruction_name(uint8_t opcode){
    switch(opcode){
        case 0x63: return "BRANCH";
        case 0x67: return "JARL";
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

//Retourne le type d'encodage correspondant au type de l'instruction
const char* get_instruction_encoding(const char *instruction_name){
    for (int i = 0; i < sizeof(instructions) / sizeof(instructions[0]); i++){
        if (strcmp(instructions[i].name,instruction_name)==0){
            return instructions[i].encoding; 
        }
    }
    return UNKNOW_VALUE;
}

//Ouvre le fichier binaire, lit les instructions 32 bits, décode chaque mot, et écrit les résultats dans un fichier CSV
void decode_file(const char *filename, FILE *output_file){
    FILE *input_file = fopen(filename,"rb");
    if (input_file == NULL) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    uint32_t instruction;
    size_t offset=0;

    while (fread(&instruction, sizeof(instruction), 1 , input_file)==1){
        printf("instruction : %u\n",instruction);
        uint8_t opcode = get_opcode(instruction);
        printf("opcode : %u\n",opcode);
        const char *instruction_name = get_instruction_name(opcode);
        const char *encoding = get_instruction_encoding(instruction_name);
        
        if(strcmp(instruction_name,UNKNOW_VALUE)==0){
            fprintf(output_file,"Instruction 0x%08x is not supported at offset %08zx for word %08x\n", instruction, offset, instruction);
            printf("Instruction 0x%08x is not supported at offset %08zx for word %08x\n", instruction, offset, instruction);
        }else{
            fprintf(output_file,"%08zx,%08x,%s,%s\n",offset, instruction, instruction_name, encoding);
            printf("%08zx,%08x,%s,%s\n",offset, instruction, instruction_name, encoding);
        }
        
        offset += sizeof(instruction);
    }
    fclose(input_file);
}

//Affiche l'aide en anglais dans le terminal.
void print_help_en(){
    printf("An RV32I RISC-V instruction decoder\n");
    printf("Usage:          decode_riscv [OPTIONS] <BIN_FILE>\n");
    printf("    <BIN_FILE>  Path to the binary file containing 32-bit executable instructions\n");
    printf("Options:\n");
    printf("    -h, --help  Show this help message\n");
}

//Affiche l'aide en français dans le terminal
void print_help_fr(){
    printf("Un décodeur d'instruction RISC-V RV32I\n");
    printf("Utilisation:        decode_riscv [OPTIONS] <BIN_FILE>\n");
    printf("Arguments:\n");
    printf("    <BIN_FILE>      Un fichier au format binaire contenant les instructions à décoder\n");
    printf("Options:\n");
    printf("    -h, --help      Affiche ce message d'aide\n");
}

//Affiche l'aide sélectionné
void print_help(){
    print_help_fr();
}

//Affiche le message d'aide
int main(int argc, char *argv[]){
    if (argc<2){
        fprintf(stderr,"Error: Missing file argument.\n");
        print_help();
        return EXIT_FAILURE;
    }

    if (strcmp(argv[1],"-h")==0){
        print_help();
        return EXIT_SUCCESS;
    }
    else if (strcmp(argv[1],"--help")==0){
        print_help();
        return EXIT_SUCCESS;
    }

    if(argc != 2){
        fprintf(stderr,"Error: Invalid number off arguments.\n");
        print_help();
        return EXIT_FAILURE;
    }

    FILE *output_file = fopen(OUTPUT_NAME,"w");
    
    if (output_file == NULL){
        perror("Failed to create output file");
        return EXIT_FAILURE;
    }

    printf("offset,valeur,opcode,encoding\n");
    fprintf(output_file,"offset,valeur,opcode,encoding\n");

    decode_file(argv[1],output_file);

    fclose(output_file);
    return EXIT_SUCCESS;
}


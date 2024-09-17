#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <fcntl.h>

int decode_riscv(const char *binary_file);
int read_32b(int fd, const uint32_t word, char *line);
int file_size(int fd);

#define DESC "Un décodeur d'instruction RISC-V RV32I\
Utilisation: decode_riscv [OPTIONS] FICHIER_BIN\
Arguments:\
FICHIER_BIN Un fichier au format binaire contenant les instructions à décoder\
Options:\
-h Affiche ce message d'aide"

enum inst_opcodes {
    BRANCH =    0b1100011,
    JALR =      0b1100111,
    LOAD =      0b0000011,
    MISC_MEM =  0b0001111,
    OP_IMM =    0b0010011,
    SYSTEM =    0b1110011,
    JAL =       0b1101111,
    OP =        0b0110011,
    STORE =     0b0100011,
    AUIPC =     0b0010111,
    LUI =       0b0110111
};

char *const inst_encode[] = {
	[BRANCH] =      "S_B",
	[JALR] =        "I",
    [LOAD] =        "I",
    [MISC_MEM] =    "I",
    [OP_IMM] =      "I",
    [SYSTEM] =      "I",
    [JAL] =         "U_J",
    [OP] =          "R",
    [STORE] =       "S",
    [AUIPC] =       "U",
    [LUI] =         "U"
};

int main(int argc, char const *argv[])
{
    if(argc < 2) 
    {
        perror(DESC);
        return -1;
    }
    const char *arg = argv[1];
    if(arg[0] == '-')
    {
        if(strcmp("-h",arg) == 0)
        {
            printf(DESC);
            return 0;
        }
        else
        {
            perror(DESC);
        return -1;
        }
    }
    else
    {
        return decode_riscv(argv[1]);
    }
}

#define WORD_SIZE 32
int decode_riscv(const char *binary_file)
{
    char fd;
    if ((fd = open(binary_file, O_RDONLY)) < 0)
    {
        perror("error_opening_file");
        return -1;
    }
    int size = file_size(fd);
    int readed_bytes = 0;
    char result = "";
    char line = "";
    uint32_t word;
    while(readed_bytes < size)
    {
        if (read(fd, word, WORD_SIZE))
        {
            perror("erreur_reading_word");
            close_file(fd);
            return -1;
        }
        read_32b(fd, word, line);
        strcat(result, line);
    }
    close_file(fd);
    return 0;
}

int read_32b(int fd, const uint32_t word, char *line) {
    uint8_t opcode;
    if(read(word, opcode, 6) == -1)
    {
        perror("erreur_copy_reading");
        close_file(fd);
        return -1;
    }
    line = "" + opcode;
    return 0;
}

int file_size(int fd)
{
    lseek(fd, 0, SEEK_CUR);
    off_t size = lseek(fd, 0, SEEK_END);
    lseek(fd, 0, SEEK_SET);
    return size;
}

int close_file(int fd)
{
    if (close(fd) == -1)
    {
        perror("error_closing_file");
        return -1;
    }
    return 0;
}

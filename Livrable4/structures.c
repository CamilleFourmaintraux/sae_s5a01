typedef struct instruction
{
    char *inst_name;
    char *opcode_name;
    uint8_t opcode_val;
    char *encoding_type;
    uint8_t funct3;
    uint8_t funct5;
    uint8_t funct7;
} instruction;

struct word_s
{
    bool ready;
    char *name;
    int encoding;
    int8_t rd;
    uint8_t rs1;
    uint8_t rs2;
    int32_t imm;
} word_default = {false};

typedef struct word_s word;

typedef struct riscv_cpu
{
    uint32_t regs[32];
    uint32_t pc;
} riscv_cpu;

bool debug_mode = false;
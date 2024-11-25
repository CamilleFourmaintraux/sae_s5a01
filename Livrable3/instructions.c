typedef struct instruction
{
    char *inst_name;
    char *opcode_name;
    uint8_t opcode_val;
    char *encoding_type;
    uint8_t funct3;
    uint8_t funct7;
} instruction;

void print_instruction(instruction inst);
int filter(instruction *src, int size_src, instruction *dest, int filter, uint8_t val);

struct instruction insts[] = {
    {"beq", "BRANCH", 0b1100011, "S_B", 0b000, 0},
    {"bne", "BRANCH", 0b1100011, "S_B", 0b001, 0},
    {"blt", "BRANCH", 0b1100011, "S_B", 0b100, 0},
    {"bge", "BRANCH", 0b1100011, "S_B", 0b101, 0},
    {"bltu", "BRANCH", 0b1100011, "S_B", 0b110, 0},
    {"bgeu", "BRANCH", 0b1100011, "S_B", 0b111, 0},

    {"lb", "LOAD", 0b0000011, "I", 0b000, 0},
    {"lh", "LOAD", 0b0000011, "I", 0b001, 0},
    {"lw", "LOAD", 0b0000011, "I", 0b010, 0},
    {"lbu", "LOAD", 0b0000011, "I", 0b100, 0},
    {"lhu", "LOAD", 0b0000011, "I", 0b101, 0},
    {"fence", "MISC-MEM", 0b0001111, "I", 0b000, 0},
    {"addi", "OP-IMM", 0b0010011, "I", 0b000, 0},
    {"slti", "OP-IMM", 0b0010011, "I", 0b010, 0},
    {"sltiu", "OP-IMM", 0b0010011, "I", 0b011, 0},
    {"xori", "OP-IMM", 0b0010011, "I", 0b100, 0},
    {"ori", "OP-IMM", 0b0010011, "I", 0b110, 0},
    {"andi", "OP-IMM", 0b0010011, "I", 0b111, 0},
    {"slli", "OP-IMM", 0b0010011, "I", 0b001, 0},
    {"srli", "OP-IMM", 0b0010011, "I", 0b101, 0b0000000},
    {"srai", "OP-IMM", 0b0010011, "I", 0b101, 0b0100000},
    {"jalr", "JALR", 0b1100111, "I", 0, 0},
    {"ebreak", "SYSTEM", 0b1110011, "I", 0b000, 0b000000000001},

    {"jal", "JAL", 0b1101111, "U_J", 0, 0},

    {"add", "OP", 0b0110011, "R", 0b000, 0b0000000},
    {"sub", "OP", 0b0110011, "R", 0b000, 0b0100000},
    {"sll", "OP", 0b0110011, "R", 0b001, 0},
    {"slt", "OP", 0b0110011, "R", 0b010, 0},
    {"sltu", "OP", 0b0110011, "R", 0b011, 0},
    {"xor", "OP", 0b0110011, "R", 0b100, 0},
    {"srl", "OP", 0b0110011, "R", 0b101, 0b0000000},
    {"sra", "OP", 0b0110011, "R", 0b101, 0b0100000},
    {"or", "OP", 0b0110011, "R", 0b110, 0},
    {"and", "OP", 0b0110011, "R", 0b111, 0},

    {"sb", "STORE", 0b0100011, "S", 0b000, 0},
    {"sh", "STORE", 0b0100011, "S", 0b001, 0},
    {"sw", "STORE", 0b0100011, "S", 0b010, 0},
    
    {"auipc", "AUIPC", 0b0010111, "U", 0, 0},
    {"lui", "LUI", 0b0110111, "U", 0, 0},
};
const int SIZE_INSTS = sizeof(insts) / sizeof(insts[0]);

enum filters
{
    OPCODE = 0,
    FUNCT_3 = 1,
    FUNCT_7 = 2,
};

void print_instruction(instruction inst)
{
    printf("inst_name: %s\topcode_name: %s\tencoding_type: %s\tfunct3: %02x\tfunct7: %02x\n",
           inst.inst_name,
           inst.opcode_name,
           inst.encoding_type,
           inst.funct3,
           inst.funct7);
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

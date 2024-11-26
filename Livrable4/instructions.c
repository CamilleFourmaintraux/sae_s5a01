struct instruction insts[] = {
    {"beq",         "BRANCH",   0b1100011,   "S_B", 0b000,  0,        0},
    {"bne",         "BRANCH",   0b1100011,   "S_B", 0b001,  0,        0},
    {"blt",         "BRANCH",   0b1100011,   "S_B", 0b100,  0,        0},
    {"bge",         "BRANCH",   0b1100011,   "S_B", 0b101,  0,        0},
    {"bltu",        "BRANCH",   0b1100011,   "S_B", 0b110,  0,        0},
    {"bgeu",        "BRANCH",   0b1100011,   "S_B", 0b111,  0,        0},
            
    {"lb",          "LOAD",     0b0000011,   "I",   0b000,  0,        0},
    {"lh",          "LOAD",     0b0000011,   "I",   0b001,  0,        0},
    {"lw",          "LOAD",     0b0000011,   "I",   0b010,  0,        0},
    {"lbu",         "LOAD",     0b0000011,   "I",   0b100,  0,        0},
    {"lhu",         "LOAD",     0b0000011,   "I",   0b101,  0,        0},
    {"fence",       "MISC-MEM", 0b0001111,   "I",   0b000,  0,        0},
    {"addi",        "OP-IMM",   0b0010011,   "I",   0b000,  0,        0},
    {"slti",        "OP-IMM",   0b0010011,   "I",   0b010,  0,        0},
    {"sltiu",       "OP-IMM",   0b0010011,   "I",   0b011,  0,        0},
    {"xori",        "OP-IMM",   0b0010011,   "I",   0b100,  0,        0},
    {"ori",         "OP-IMM",   0b0010011,   "I",   0b110,  0,        0},
    {"andi",        "OP-IMM",   0b0010011,   "I",   0b111,  0,        0},
    {"slli",        "OP-IMM",   0b0010011,   "I",   0b001,  0,        0},
    {"srli",        "OP-IMM",   0b0010011,   "I",   0b101,  0,        0b0000000},
    {"srai",        "OP-IMM",   0b0010011,   "I",   0b101,  0,        0b0100000},
    {"jalr",        "JALR",     0b1100111,   "I",   0,      0,        0},
    {"ebreak",      "SYSTEM",   0b1110011,   "I",   0b000,  0,        0b0000001},

    {"jal",         "JAL",      0b1101111,   "U_J", 0,      0,        0},

    {"add",         "OP",       0b0110011,   "R",   0b000,  0,        0b0000000},
    {"sub",         "OP",       0b0110011,   "R",   0b000,  0,        0b0100000},
    {"sll",         "OP",       0b0110011,   "R",   0b001,  0,        0},
    {"slt",         "OP",       0b0110011,   "R",   0b010,  0,        0},
    {"sltu",        "OP",       0b0110011,   "R",   0b011,  0,        0},
    {"xor",         "OP",       0b0110011,   "R",   0b100,  0,        0},
    {"srl",         "OP",       0b0110011,   "R",   0b101,  0,        0b0000000},
    {"sra",         "OP",       0b0110011,   "R",   0b101,  0,        0b0100000},
    {"or",          "OP",       0b0110011,   "R",   0b110,  0,        0},
    {"and",         "OP",       0b0110011,   "R",   0b111,  0,        0},

    //// multiply extension ////            
    {"mul",         "OP",       0b0110011,   "R",   0b000,  0,        0b0000001},
    {"mulh",        "OP",       0b0110011,   "R",   0b001,  0,        0b0000001},
    {"mulhsu",       "OP",       0b0110011,   "R",   0b010,  0,        0b0000001},
    {"mulhu",        "OP",       0b0110011,   "R",   0b011,  0,        0b0000001},
    {"div",         "OP",       0b0110011,   "R",   0b100,  0,        0b0000001},
    {"divu",        "OP",       0b0110011,   "R",   0b101,  0,        0b0000001},
    {"rem",         "OP",       0b0110011,   "R",   0b110,  0,        0b0000001},
    {"remu",        "OP",       0b0110011,   "R",   0b111,  0,        0b0000001},
    ////////////////////////////

    {"sb",          "STORE",    0b0100011,   "S",   0b000,  0,        0},
    {"sh",          "STORE",    0b0100011,   "S",   0b001,  0,        0},
    {"sw",          "STORE",    0b0100011,   "S",   0b010,  0,        0},

    {"auipc",       "AUIPC",    0b0010111,   "U",   0,      0,        0},
    {"lui",         "LUI",      0b0110111,   "U",   0,      0,        0},



    //// floating point extension ////
    {"flw",         "RV32F",    0b0000111,   "F-1", 0b010,  0,        0}, // opcode, funct3 -> rd, rs1, imm[11:0]

    {"fsw",         "RV32F",    0b0100111,   "F-2", 0b010,  0,        0}, // opcode, funct3 -> rd, rs1, rs2, imm[11:5], imm[4:0]

    {"fmadd.s",     "RV32F",    0b1000011,   "F-3", 0,      0,        0}, // opcode -> rd, rs1, rs2, rs3
    {"fmsub.s",     "RV32F",    0b1000111,   "F-3", 0,      0,        0},
    {"fnmadd.s",    "RV32F",    0b1001011,   "F-3", 0,      0,        0},
    {"fnmsub.s",    "RV32F",    0b1001111,   "F-3", 0,      0,        0},

    {"fadd.s",      "RV32F",    0b1010011,   "F-4", 0,      0,        0b0000000}, // opcode, funct7 -> rd, rs1, rs2
    {"fsub.s",      "RV32F",    0b1010011,   "F-4", 0,      0,        0b0000100},
    {"fmul.s",      "RV32F",    0b1010011,   "F-4", 0,      0,        0b0001000},
    {"fdiv.s",      "RV32F",    0b1010011,   "F-4", 0,      0,        0b0001100},

    {"fsqrt.s",     "RV32F",    0b1010011,   "F-5", 0,      0b00000,  0b0101100}, // opcode, funct5, funct7 -> rd, rs1
    {"fcvt.w.s",    "RV32F",    0b1010011,   "F-5", 0,      0b00000,  0b1100000},
    {"fcvt.wu.s",   "RV32F",    0b1010011,   "F-5", 0,      0b00001,  0b1100000},
    {"fcvt.s.w",    "RV32F",    0b1010011,   "F-5", 0,      0b00000,  0b1101000},
    {"fcvt.s.w",    "RV32F",    0b1010011,   "F-5", 0,      0b00001,  0b1101000},
    
    {"fsgnj.s",     "RV32F",    0b1010011,   "F-6", 0b000,  0,        0b0010000}, // opcode, funct3, funct7 -> rd, rs1, rs2
    {"fsgnjn.s",    "RV32F",    0b1010011,   "F-6", 0b001,  0,        0b0010000},
    {"fsgnjx.s",    "RV32F",    0b1010011,   "F-6", 0b010,  0,        0b0010000},
    {"fmin.s",      "RV32F",    0b1010011,   "F-6", 0b000,  0,        0b0010100},
    {"fmax.s",      "RV32F",    0b1010011,   "F-6", 0b001,  0,        0b0010100},
    {"feq.s",       "RV32F",    0b1010011,   "F-6", 0b010,  0,        0b1010000},
    {"flt.s",       "RV32F",    0b1010011,   "F-6", 0b001,  0,        0b1010000},
    {"fle.s",       "RV32F",    0b1010011,   "F-6", 0b000,  0,        0b1010000},

    {"fmv.x.w",     "RV32F",    0b1010011,   "F-7", 0b000,  0b00000,  0b1110000}, // opcode, funct3, funct5, funct7 -> rd, rs1
    {"fclass.s",    "RV32F",    0b1010011,   "F-7", 0b010,  0b00000,  0b1110000},
    {"fcvt.s.w",    "RV32F",    0b1010011,   "F-7", 0b000,  0b00000,  0b1111000},
    //////////////////////////////////
};
const int SIZE_INSTS = sizeof(insts) / sizeof(insts[0]);

enum filters
{
    OPCODE = 0,
    FUNCT_3 = 1,
    FUNCT_5 = 2,
    FUNCT_7 = 3,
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
        uint8_t val_to_comp;
        switch (filter)
        {
            case OPCODE:
            val_to_comp = inst.opcode_val;
                break;
            case FUNCT_3:
            val_to_comp = inst.funct3;
                break;
            case FUNCT_5:
            val_to_comp = inst.funct5;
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

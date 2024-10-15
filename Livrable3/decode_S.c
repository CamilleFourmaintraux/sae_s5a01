int print_S(uint32_t offset, uint32_t word, instruction *insts_S, int size);
int execute_S(uint32_t offset, uint32_t word, instruction *insts_S, int size, riscv_cpu *state, char *memory);
void sb(riscv_cpu *state, int rs1, int rs2, int imm, char *memory);
void sh(riscv_cpu *state, int rs1, int rs2, int imm, char *memory);
void sw(riscv_cpu *state, int rs1, int rs2, int imm, char *memory);

int print_S(uint32_t offset, uint32_t word, instruction *insts_S, int size)
{
    uint8_t imm_1 =  (word >> 7) & 0x1f;
    uint8_t funct3 = (word >> 12) & 0x7;
    uint8_t rs1 =    (word >> 15) & 0x1f;
    uint8_t rs2 =    (word >> 20) & 0x1f;
    uint8_t imm_2 =  (word >> 25) & 0x7f;
    uint16_t imm =   (imm_2 << 5) | imm_1;
    instruction final_inst;
    bool inst_found = false;
    if (size == 1)
    {
        final_inst = insts_S[0];
        inst_found = true;
    }
    instruction f_f3[size];
    if((size = filter(insts_S, size, f_f3, FUNCT_3, funct3)) == 1 && !inst_found)
    {
        final_inst = f_f3[0];
        inst_found = true;
    }

    if(!inst_found)
    {
        return -1;
    }

    char *name = final_inst.inst_name;
    printf("%08x: %s\t\tx%d, x%d, %d\t// 0x%x\n", offset, name, rs1, rs2, imm, imm);
    return 0;
}

int execute_S(uint32_t offset, uint32_t word, instruction *insts_S, int size, riscv_cpu *state, char *memory)
{
    uint8_t imm_1 =  (word >> 7) & 0x1f;
    uint8_t funct3 = (word >> 12) & 0x7;
    uint8_t rs1 =    (word >> 15) & 0x1f;
    uint8_t rs2 =    (word >> 20) & 0x1f;
    uint8_t imm_2 =  (word >> 25) & 0x7f;
    uint16_t imm =   (imm_2 << 5) | imm_1;
    instruction final_inst;
    bool inst_found = false;
    if (size == 1)
    {
        final_inst = insts_S[0];
        inst_found = true;
    }
    instruction f_f3[size];
    if((size = filter(insts_S, size, f_f3, FUNCT_3, funct3)) == 1 && !inst_found)
    {
        final_inst = f_f3[0];
        inst_found = true;
    }

    if(!inst_found)
    {
        return -1;
    }

    char *name = final_inst.inst_name;
    printf("%08x: %s\t\tx%d, x%d, %d\t// 0x%x\n", offset, name, rs1, rs2, imm, imm);
    if (strcmp(name,"sb") == 0)
    {
        sb(state, rs1, rs2, imm, memory);
    }
    else if (strcmp(name,"sh") == 0)
    {
        sh(state, rs1, rs2, imm, memory);
    }
    else if (strcmp(name,"sw") == 0)
    {
        sw(state, rs1, rs2, imm, memory);
    }
    return 0;
}

void sb(riscv_cpu *state, int rs1, int rs2, int imm, char *memory)
{
    memory[(uint8_t)(state->regs[rs1] + imm)] = state->regs[rs2];
    state->pc += 4;
}

void sh(riscv_cpu *state, int rs1, int rs2, int imm, char *memory)
{
    memory[(uint16_t)(state->regs[rs1] + imm)] = state->regs[rs2];
    state->pc += 4;
}

void sw(riscv_cpu *state, int rs1, int rs2, int imm, char *memory)
{
    memory[(uint32_t)(state->regs[rs1] + imm)] = state->regs[rs2];
    state->pc += 4;
}
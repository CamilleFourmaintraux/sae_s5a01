void print_S_B(uint32_t offset, uint32_t word, instruction *insts_S, int size);
void execute_S_B(uint32_t offset, uint32_t word, instruction *insts_S, int size, riscv_cpu *state);
void bqe(riscv_cpu *state, int rs1, int rs2, int imm);
void bne(riscv_cpu *state, int rs1, int rs2, int imm);
void blt(riscv_cpu *state, int rs1, int rs2, int imm);
void bge(riscv_cpu *state, int rs1, int rs2, int imm);
void bltu(riscv_cpu *state, int rs1, int rs2, int imm);
void bgeu(riscv_cpu *state, int rs1, int rs2, int imm);

void print_S_B(uint32_t offset, uint32_t word, instruction *insts_S, int size)
{
    uint8_t imm_1 =  (word >> 7) & 0x1;
    uint8_t imm_2 =  (word >> 8) & 0xf;
    uint8_t funct3 = (word >> 12) & 0x3;
    uint8_t rs1 =    (word >> 15) & 0x1f;
    uint8_t rs2 =    (word >> 20) & 0x1f;
    uint8_t imm_3 =  (word >> 25) & 0x2f;
    uint8_t imm_4 =  (word >> 31) & 0x1;
    uint16_t imm = (imm_4 << 11) | (imm_3 << 5) | (imm_2 << 1) | imm_1;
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
    char *name = final_inst.inst_name;
    printf("%08x: %s\t\tx%d, x%d, %d\t// 0x%x", offset, name, rs1, rs2, imm, imm);
}

void execute_S_B(uint32_t offset, uint32_t word, instruction *insts_S, int size, riscv_cpu *state)
{
    uint8_t imm_1 =  (word >> 7) & 0x1;
    uint8_t imm_2 =  (word >> 8) & 0xf;
    uint8_t funct3 = (word >> 12) & 0x3;
    uint8_t rs1 =    (word >> 15) & 0x1f;
    uint8_t rs2 =    (word >> 20) & 0x1f;
    uint8_t imm_3 =  (word >> 25) & 0x2f;
    uint8_t imm_4 =  (word >> 31) & 0x1;
    uint16_t imm = (imm_4 << 11) | (imm_3 << 5) | (imm_2 << 1) | imm_1;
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
    char *name = final_inst.inst_name;
    if (strcmp(name,"bqe") == 0)
    {
        bqe(state, rs1, rs2, imm);
    }
    else if (strcmp(name,"bne") == 0)
    {
        bne(state, rs1, rs2, imm);
    }
    else if (strcmp(name,"blt") == 0)
    {
        blt(state, rs1, rs2, imm);
    }
    else if (strcmp(name,"bge") == 0)
    {
        bge(state, rs1, rs2, imm);
    }
    else if (strcmp(name,"bltu") == 0)
    {
        bltu(state, rs1, rs2, imm);
    }
    else if (strcmp(name,"bgeu") == 0)
    {
        bgeu(state, rs1, rs2, imm);
    }
}

void bqe(riscv_cpu *state, int rs1, int rs2, int imm)
{
    if (state->regs[rs1] == state->regs[rs2])
    {
        state->pc += imm;
    }
}

void bne(riscv_cpu *state, int rs1, int rs2, int imm)
{
    if (state->regs[rs1] != state->regs[rs2])
    {
        state->pc += imm;
    }
}

void blt(riscv_cpu *state, int rs1, int rs2, int imm)
{
    if (((signed) state->regs[rs1]) < ((signed) state->regs[rs2]))
    {
        state->pc += imm;
    }
}

void bge(riscv_cpu *state, int rs1, int rs2, int imm)
{
    if (((signed) state->regs[rs1]) > ((signed) state->regs[rs2]))
    {
        state->pc += imm;
    }
}

void bltu(riscv_cpu *state, int rs1, int rs2, int imm)
{
    if (((unsigned) state->regs[rs1]) < ((unsigned) state->regs[rs2]))
    {
        state->pc += imm;
    }
}

void bgeu(riscv_cpu *state, int rs1, int rs2, int imm)
{
    if (((unsigned) state->regs[rs1]) > ((unsigned) state->regs[rs2]))
    {
        state->pc += imm;
    }
}
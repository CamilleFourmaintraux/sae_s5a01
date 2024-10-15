int print_R(uint32_t offset, uint32_t word, instruction *insts_R, int size);
int execute_R(uint32_t offset, uint32_t word, instruction *insts_R, int size, riscv_cpu *state);
void add(riscv_cpu *state, int rd, int rs1, int rs2);
void slt(riscv_cpu *state, int rd, int rs1, int rs2);
void sltu(riscv_cpu *state, int rd, int rs1, int rs2);
void _and(riscv_cpu *state, int rd, int rs1, int rs2);
void _or(riscv_cpu *state, int rd, int rs1, int rs2);
void _xor(riscv_cpu *state, int rd, int rs1, int rs2);
void sll(riscv_cpu *state, int rd, int rs1, int rs2);
void srl(riscv_cpu *state, int rd, int rs1, int rs2);
void sra(riscv_cpu *state, int rd, int rs1, int rs2);
void sub(riscv_cpu *state, int rd, int rs1, int rs2);

int print_R(uint32_t offset, uint32_t word, instruction *insts_R, int size)
{
    uint8_t rd =     (word >> 7) & 0x1f;
    uint8_t funct3 = (word >> 12) & 0x7;
    uint8_t rs1 =    (word >> 15) & 0x1f;
    uint8_t rs2 =    (word >> 20) & 0x1f;
    uint8_t funct7 = (word >> 25) & 0x7f;
    instruction final_inst;
    bool inst_found = false;
    if (size == 1)
    {
        final_inst = insts_R[0];
        inst_found = true;
    }
    instruction f_f3[size];
    if ((size = filter(insts_R, size, f_f3, FUNCT_3, funct3)) == 1 && !inst_found)
    {
        final_inst = f_f3[0];
        inst_found = true;
    }
    instruction f_f7[size];
    if ((size = filter(f_f3, size, f_f7, FUNCT_7, funct7)) == 1 && !inst_found)
    {
        final_inst = f_f7[0];
        inst_found = true;
    }

    if(!inst_found)
    {
        return -1;
    }
    
    char *name = final_inst.inst_name;
    printf("%08x: %s\t\tx%d, x%d, x%d\n", offset, name, rd, rs1, rs2);
    return 0;
}

int execute_R(uint32_t offset, uint32_t word, instruction *insts_R, int size, riscv_cpu *state)
{
    uint8_t rd = (word >> 7) & 0x1f;
    uint8_t funct3 = (word >> 12) & 0x7;
    uint8_t rs1 = (word >> 15) & 0x1f;
    uint8_t rs2 = (word >> 20) & 0x1f;
    uint8_t funct7 = (word >> 25) & 0x7f;
    instruction final_inst;
    bool inst_found = false;
    if (size == 1)
    {
        final_inst = insts_R[0];
        inst_found = true;
    }
    instruction f_f3[size];
    if ((size = filter(insts_R, size, f_f3, FUNCT_3, funct3)) == 1 && !inst_found)
    {
        final_inst = f_f3[0];
        inst_found = true;
    }
    instruction f_f7[size];
    if ((size = filter(f_f3, size, f_f7, FUNCT_7, funct7)) == 1 && !inst_found)
    {
        final_inst = f_f7[0];
        inst_found = true;
    }

    if(!inst_found)
    {
        return -1;
    }

    char *name = final_inst.inst_name;
    printf("%08x: %s\t\tx%d, x%d, x%d\n", offset, name, rd, rs1, rs2);

    if (strcmp(name, "add") == 0)
    {
        add(state, rd, rs1, rs2);
    }
    else if (strcmp(name, "slt") == 0)
    {
        slt(state, rd, rs1, rs2);
    }
    else if (strcmp(name, "sltu") == 0)
    {
        sltu(state, rd, rs1, rs2);
    }
    else if (strcmp(name, "and") == 0)
    {
        _and(state, rd, rs1, rs2);
    }
    else if (strcmp(name, "or") == 0)
    {
        _or(state, rd, rs1, rs2);
    }
    else if (strcmp(name, "xor") == 0)
    {
        _xor(state, rd, rs1, rs2);
    }
    else if (strcmp(name, "sll") == 0)
    {
        sll(state, rd, rs1, rs2);
    }
    else if (strcmp(name, "srl") == 0)
    {
        srl(state, rd, rs1, rs2);
    }
    else if (strcmp(name, "sra") == 0)
    {
        sra(state, rd, rs1, rs2);
    }
    else if (strcmp(name, "sub") == 0)
    {
        sub(state, rd, rs1, rs2);
    }
    return 0;
}

void add(riscv_cpu *state, int rd, int rs1, int rs2)
{
    state->regs[rd] = state->regs[rs1] + state->regs[rs2];
    state->pc += 4;
}

void slt(riscv_cpu *state, int rd, int rs1, int rs2)
{
    state->regs[rd] = state->regs[rs1] < state->regs[rs2];
    state->pc += 4;
}

void sltu(riscv_cpu *state, int rd, int rs1, int rs2)
{
    state->regs[rd] = ((unsigned)state->regs[rs1]) < ((unsigned)state->regs[rs2]);
    state->pc += 4;
}

void _and(riscv_cpu *state, int rd, int rs1, int rs2)
{
    state->regs[rd] = state->regs[rs1] & state->regs[rs2];
    state->pc += 4;
}

void _or(riscv_cpu *state, int rd, int rs1, int rs2)
{
    state->regs[rd] = state->regs[rs1] | state->regs[rs2];
    state->pc += 4;
}

void _xor(riscv_cpu *state, int rd, int rs1, int rs2)
{
    state->regs[rd] = state->regs[rs1] ^ state->regs[rs2];
    state->pc += 4;
}

void sll(riscv_cpu *state, int rd, int rs1, int rs2)
{
    state->regs[rd] = state->regs[rs1] << state->regs[rs2];
    state->pc += 4;
}

void srl(riscv_cpu *state, int rd, int rs1, int rs2)
{
    state->regs[rd] = ((unsigned)state->regs[rs1]) >> ((unsigned)state->regs[rs2]);
    state->pc += 4;
}

void sra(riscv_cpu *state, int rd, int rs1, int rs2)
{
    state->regs[rd] = ((signed)state->regs[rs1]) >> ((signed)state->regs[rs2]);
    state->pc += 4;
}

void sub(riscv_cpu *state, int rd, int rs1, int rs2)
{
    state->regs[rd] = state->regs[rs1] - state->regs[rs2];
    state->pc += 4;
}
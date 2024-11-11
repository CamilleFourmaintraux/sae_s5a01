int print_R(uint32_t offset, word *w);
int execute_R(word *w, riscv_cpu *state, char *memory);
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

int print_R(uint32_t offset, word *w)
{
    printf("%08x: %s\tx%d, x%d, x%d\n", offset, w->name, w->rd, w->rs1, w->rs2);
    return 0;
}

int execute_R(word *w, riscv_cpu *state, char *memory)
{
    char *name = w->name;
    uint8_t rd = w->rd;
    uint8_t rs1 = w->rs1;
    uint8_t rs2 = w->rs2;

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
    else
    {
        printf("error: unknown word named %s\n", w->name);
        return -1;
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
    state->regs[rd] = ((int32_t) state->regs[rs1]) < ((int32_t) state->regs[rs2]) ? 1 : 0;
    state->pc += 4;
}

void sltu(riscv_cpu *state, int rd, int rs1, int rs2)
{
    state->regs[rd] = ((uint32_t)state->regs[rs1]) < ((uint32_t)state->regs[rs2]);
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
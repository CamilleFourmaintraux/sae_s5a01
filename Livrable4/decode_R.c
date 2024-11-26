int display_R(word *w)
{
    printf("%s\tx%d, x%d, x%d\n", w->name, w->rd, w->rs1, w->rs2);
    return 0;
}

int execute_R(word *w, riscv_cpu *state)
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
    else if (strcmp(name, "mul") == 0)
    {
        _mul(state, rd, rs1, rs2);
    }
    else if (strcmp(name, "mulh") == 0)
    {
        mulh(state, rd, rs1, rs2);
    }
    else if (strcmp(name, "mulhsu") == 0)
    {
        mulhsu(state, rd, rs1, rs2);
    }
    else if (strcmp(name, "mulhu") == 0)
    {
        mulhu(state, rd, rs1, rs2);
    }
    else if (strcmp(name, "div") == 0)
    {
        _div(state, rd, rs1, rs2);
    }
    else if (strcmp(name, "divu") == 0)
    {
        divu(state, rd, rs1, rs2);
    }
    else if (strcmp(name, "rem") == 0)
    {
        rem(state, rd, rs1, rs2);
    }
    else if (strcmp(name, "remu") == 0)
    {
        remu(state, rd, rs1, rs2);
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



void _mul(riscv_cpu *state, int rd, int rs1, int rs2)
{
    state->regs[rd] = (int32_t) state->regs[rs1] * (int32_t) state->regs[rs2];
    state->pc += 4;

}

void mulh(riscv_cpu *state, int rd, int rs1, int rs2)
{
    int32_t a = (int32_t) state->regs[rs1];
    int32_t b = (int32_t) state->regs[rs2];
    int64_t value = ((int64_t) a) * ((int64_t) b);
    state->regs[rd] = value >> 32;
    state->pc += 4;
}

void mulhsu(riscv_cpu *state, int rd, int rs1, int rs2)
{
    int32_t a = (int32_t) state->regs[rs1];
    uint32_t b = (uint32_t) state->regs[rs2];
    int64_t value = ((int64_t) a) * ((uint64_t) b);
    state->regs[rd] = value >> 32;
    state->pc += 4;
}

void mulhu(riscv_cpu *state, int rd, int rs1, int rs2)
{
    uint32_t a = (uint32_t) state->regs[rs1];
    uint32_t b = (uint32_t) state->regs[rs2];
    int64_t value = ((uint64_t) a) * ((uint64_t) b);
    state->regs[rd] = value >> 32;
    state->pc += 4;
}

void _div(riscv_cpu *state, int rd, int rs1, int rs2)
{
    int32_t a = state->regs[rs1];
    int32_t b = state->regs[rs2];
    if(b == 0)
    {
        state->regs[rd] = -1;
    }
    else if (a == INT32_MIN && b == -1)
    {
        state->regs[rd] = INT32_MIN;
    }
    else
    {
        state->regs[rd] = (int32_t) (a / b);
    }
    state->pc += 4;
}

void divu(riscv_cpu *state, int rd, int rs1, int rs2)
{
    uint32_t a = state->regs[rs1];
    uint32_t b = state->regs[rs2];
    if(b == 0)
    {
        state->regs[rd] = UINT32_MAX;
    }
    else
    {
        state->regs[rd] = (uint32_t) (a / b);
    }
    state->pc += 4;
}

void rem(riscv_cpu *state, int rd, int rs1, int rs2)
{
    int32_t a = state->regs[rs1];
    int32_t b = state->regs[rs2];
    if(b == 0)
    {
        state->regs[rd] = a;
    }
    else if (a == INT32_MIN && b == -1)
    {
        state->regs[rd] = 0;
    }
    else
    {
        state->regs[rd] = (int32_t) (a % b);
    }
    state->pc += 4;
}

void remu(riscv_cpu *state, int rd, int rs1, int rs2)
{
    uint32_t a = state->regs[rs1];
    uint32_t b = state->regs[rs2];
    if(b == 0)
    {
        state->regs[rd] = a;
    }
    else
    {
        state->regs[rd] = (int32_t) (a % b);
    }
    state->pc += 4;
}
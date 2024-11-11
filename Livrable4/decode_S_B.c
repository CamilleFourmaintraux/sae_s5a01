int print_S_B(uint32_t offset, word *w);
int execute_S_B(word *w, riscv_cpu *state, char *memory);
void beq(riscv_cpu *state, int rs1, int rs2, int imm);
void bne(riscv_cpu *state, int rs1, int rs2, int imm);
void blt(riscv_cpu *state, int rs1, int rs2, int imm);
void bge(riscv_cpu *state, int rs1, int rs2, int imm);
void bltu(riscv_cpu *state, int rs1, int rs2, int imm);
void bgeu(riscv_cpu *state, int rs1, int rs2, int imm);

int print_S_B(uint32_t offset, word *w)
{
    printf("%08x: %s\tx%d, x%d, %d\t// 0x%x\n", offset, w->name, w->rs1, w->rs2, w->imm, w->imm);
    return 0;
}

int execute_S_B(word *w, riscv_cpu *state, char *memory)
{
    char *name = w->name;
    uint8_t rs1 = w->rs1;
    uint8_t rs2 = w->rs2;
    int32_t imm = w->imm;

    if ((imm >> 12) & 1)
    {
        imm = imm | 0xfffff000;
    }
    
    if (strcmp(name,"beq") == 0)
    {
        beq(state, rs1, rs2, imm);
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
    else
    {
        printf("error: unknown word named %s\n", w->name);
        return -1;
    }
    return 0;
}

void beq(riscv_cpu *state, int rs1, int rs2, int imm)
{
    if (state->regs[rs1] == state->regs[rs2])
    {
        state->pc += imm;
    }
    else
    {
        state->pc += 4;
    }
}

void bne(riscv_cpu *state, int rs1, int rs2, int imm)
{
    if (state->regs[rs1] != state->regs[rs2])
    {
        state->pc += imm;
    }
    else
    {
        state->pc += 4;
    }
}

void blt(riscv_cpu *state, int rs1, int rs2, int imm)
{
    if (((signed) state->regs[rs1]) < ((signed) state->regs[rs2]))
    {
        state->pc += imm;
    }
    else
    {
        state->pc += 4;
    }
}

void bge(riscv_cpu *state, int rs1, int rs2, int imm)
{
    if (((signed) state->regs[rs1]) >= ((signed) state->regs[rs2]))
    {
        state->pc += imm;
    }
    else
    {
        state->pc += 4;
    }
}

void bltu(riscv_cpu *state, int rs1, int rs2, int imm)
{
    if (((unsigned) state->regs[rs1]) < ((unsigned) state->regs[rs2]))
    {
        state->pc += imm;
    }
    else
    {
        state->pc += 4;
    }
}

void bgeu(riscv_cpu *state, int rs1, int rs2, int imm)
{
    if (((uint32_t) state->regs[rs1]) >= ((uint32_t) state->regs[rs2]))
    {
        state->pc += imm;
    }
    else
    {
        state->pc += 4;
    }
}
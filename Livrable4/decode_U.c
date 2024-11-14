int display_U(word *w)
{
    printf("%s\tx%d, %d\t// 0x%x\n", w->name, w->rd, w->imm, w->imm);
    return 0;
}

int execute_U(word *w, riscv_cpu *state)
{
    char *name = w->name;
    uint8_t rd = w->rd;
    uint32_t imm_31_12 = w->imm;
    
    if (strcmp(name,"lui") == 0)
    {
        lui(state, rd, imm_31_12);
    }
    else if (strcmp(name,"auipc") == 0)
    {
        auipc(state, rd, imm_31_12);
    }
    else
    {
        printf("error: unknown word named %s, %d\n", name, strcmp(name,"auipc"));
        return -1;
    }
    return 0;
}

void lui(riscv_cpu *state, int rd, uint32_t imm_31_12)
{
    state->regs[rd] = imm_31_12;
    state->pc += 4;
}

void auipc(riscv_cpu *state, int rd, uint32_t imm_31_12)
{
    state->regs[rd] = state->pc + (imm_31_12);
    state->pc += 4;
}
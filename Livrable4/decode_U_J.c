int display_U_J(word *w)
{
    printf("%s\tx%d, %d\t// 0x%x\n", w->name, w->rd, w->imm, w->imm);
    return 0;
}

int execute_U_J(word *w, riscv_cpu *state)
{
    uint8_t rd = w->rd;
    int32_t imm = w->imm;
    if ((imm >> 19) & 1)
    {
        imm = imm | 0xfff00000;
    }

    jal(state, rd, imm);
    return 0;
}

void jal(riscv_cpu *state, int rd, int imm)
{
    state->regs[rd] = state->pc + 4;
    state->pc += imm;
}
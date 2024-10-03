void lui(riscv_cpu *state, int rd, int imm);
void auipc(riscv_cpu *state, int rd, int imm);

void print_U(uint32_t offset, uint32_t word, instruction *insts_U, int size);
void execute_U(uint32_t offset, uint32_t word, instruction *insts_U, int size, riscv_cpu *state);

void print_U(uint32_t offset, uint32_t word, instruction *insts_U, int size)
{
    uint8_t rd =   (word >> 7) & 0x1f;
    uint32_t imm = (word >> 12) && 0x7ffff;
    char *name = insts_U->inst_name;
    printf("%08x: %s\t\tx%d, %d\t// 0x%x", offset, name, rd, imm, imm);
}

void execute_U(uint32_t offset, uint32_t word, instruction *insts_U, int size, riscv_cpu *state)
{
    uint8_t rd =   (word >> 7) & 0x1f;
    uint32_t imm = (word >> 12) && 0x7ffff;
    char *name = insts_U->inst_name;
    if (strcmp(name,"lui") == 0)
    {
        lui(state, rd, imm);
    }
    else if (strcmp(name,"auipc") == 0)
    {
        auipc(state, rd, imm);
    }
}

void lui(riscv_cpu *state, int rd, int imm)
{
    state->regs[rd] = imm << 12;
    state->pc += 4;
}

void auipc(riscv_cpu *state, int rd, int imm)
{
    state->regs[rd] = state->pc + (imm << 12);
    state->pc += 4;
}
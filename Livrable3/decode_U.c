void lui(riscv_cpu *state, int rd, int imm_31_12);
void auipc(riscv_cpu *state, int rd, int imm_31_12);

int print_U(uint32_t offset, uint32_t word, instruction *insts_U, int size);
int execute_U(uint32_t offset, uint32_t word, instruction *insts_U, int size, riscv_cpu *state);

int print_U(uint32_t offset, uint32_t word, instruction *insts_U, int size)
{
    uint8_t rd =   (word >> 7) & 0x1f;
    uint32_t imm_31_12 = word & 0xfffff000;
    char *name = insts_U->inst_name;
    printf("%08x: %s\t\tx%d, %d\t// 0x%x\n", offset, name, rd, imm_31_12, imm_31_12);
    return 0;
}

int execute_U(uint32_t offset, uint32_t word, instruction *insts_U, int size, riscv_cpu *state)
{
    uint8_t rd =   (word >> 7) & 0x1f;
    uint32_t imm_31_12 = word & 0xfffff000;
    char *name = insts_U->inst_name;
    printf("%08x: %s\t\tx%d, %d\t// 0x%x\n", offset, name, rd, imm_31_12, imm_31_12);
    if (strcmp(name,"lui") == 0)
    {
        lui(state, rd, imm_31_12);
    }
    else if (strcmp(name,"auipc") == 0)
    {
        auipc(state, rd, imm_31_12);
    }
    return 0;
}

void lui(riscv_cpu *state, int rd, int imm_31_12)
{
    state->regs[rd] = imm_31_12;
    state->pc += 4;
}

void auipc(riscv_cpu *state, int rd, int imm_31_12)
{
    state->regs[rd] = state->pc + (imm_31_12);
    state->pc += 4;
}
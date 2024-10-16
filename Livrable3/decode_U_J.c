int print_U_J(uint32_t offset, uint32_t word, instruction *insts_U, int size);
int execute_U_J(uint32_t offset, uint32_t word, instruction *insts_U, int size, riscv_cpu *state);
void jal(riscv_cpu *state, int rd, int imm);

int print_U_J(uint32_t offset, uint32_t word, instruction *insts_U, int size)
{
    uint8_t rd =         (word >> 7) & 0x1f;
    uint32_t imm_19_12 = (word >> 12) & 0xff;
    uint32_t imm_11 =    (word >> 20) & 0x1;
    uint32_t imm_10_1 =  (word >> 21) & 0x3ff;
    uint32_t imm_20 =    (word >> 31) & 0x1;
    int imm = imm_20 << 20 | imm_19_12 << 12 | imm_11 << 11 | imm_10_1 << 1 | 0x0;
    char *name = insts_U->inst_name;
    printf("%08x: %s\tx%d, %d\t// 0x%x\n", offset, name, rd, imm, imm);
    return 0;
}

int execute_U_J(uint32_t offset, uint32_t word, instruction *insts_U, int size, riscv_cpu *state)
{
    uint8_t rd =         (word >> 7) & 0x1f;
    uint8_t imm_19_12 = (word >> 12) & 0xff;
    uint8_t imm_11 =    (word >> 20) & 0x1;
    uint16_t imm_10_1 = (word >> 21) & 0x3ff;
    uint8_t imm_20 =    (word >> 31) & 0x1;
    int32_t imm = (imm_20 << 20)
                | (imm_19_12 << 12)
                | (imm_11 << 11)
                | (imm_10_1 << 1)
                | 0x0;
    if ((imm >> 19) & 1)
    {
        imm = imm | 0xfff00000;
    }
    char *name = insts_U->inst_name;
    printf("%08x: %s\tx%d, %d\t// 0x%x\n", offset, name, rd, imm, imm);
    jal(state, rd, imm);
    return 0;
}

void jal(riscv_cpu *state, int rd, int imm)
{
    state->regs[rd] = state->pc + 4;
    state->pc += imm;
}
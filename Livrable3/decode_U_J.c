void print_U_J(uint32_t offset, uint32_t word, instruction *insts_U, int size);
void execute_U_J(uint32_t offset, uint32_t word, instruction *insts_U, int size, riscv_cpu *state);
void jal(riscv_cpu *state, int rd, int imm);

void print_U_J(uint32_t offset, uint32_t word, instruction *insts_U, int size)
{
    uint8_t rd =         (word >> 7) & 0x1f;
    uint32_t imm_19_12 = (word >> 12) & 0xff;
    uint32_t imm_11 =    (word >> 20) & 0x1;
    uint32_t imm_10_1 =  (word >> 21) & 0x2ff;
    uint32_t imm_20 =    (word >> 31) & 0x1;
    uint32_t imm = imm_20 << 20 | imm_19_12 << 12 | imm_11 << 11 | imm_10_1;
    char *name = insts_U->inst_name;
    printf("%08x: %s\t\tx%d, %d\t// 0x%x", offset, name, rd, imm, imm);
}

void execute_U_J(uint32_t offset, uint32_t word, instruction *insts_U, int size, riscv_cpu *state)
{
    uint8_t rd =         (word >> 7) & 0x1f;
    uint32_t imm_19_12 = (word >> 12) & 0xff;
    uint32_t imm_11 =    (word >> 20) & 0x1;
    uint32_t imm_10_1 =  (word >> 21) & 0x2ff;
    uint32_t imm_20 =    (word >> 31) & 0x1;
    uint32_t imm = imm_20 << 20 | imm_19_12 << 12 | imm_11 << 11 | imm_10_1;
    jal(state, rd, imm);
}

void jal(riscv_cpu *state, int rd, int imm)
{
    state->regs[rd] = state->pc + 4;
    state->pc += imm;
}
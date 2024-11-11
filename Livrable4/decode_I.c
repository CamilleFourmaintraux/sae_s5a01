int print_I(uint32_t offset, word *w);
int execute_I(word *w, riscv_cpu *state, char *memory);
void addi(riscv_cpu *state, int rd, int rs1, int imm);
void lb(riscv_cpu *state, int rd, int rs1, int imm, char *memory);
void lh(riscv_cpu *state, int rd, int rs1, int imm, char *memory);
void lw(riscv_cpu *state, int rd, int rs1, int imm, char *memory);
void lbu(riscv_cpu *state, int rd, int rs1, int imm, char *memory);
void lhu(riscv_cpu *state, int rd, int rs1, int imm, char *memory);
void slti(riscv_cpu *state, int rd, int rs1, int imm);
void sltiu(riscv_cpu *state, int rd, int rs1, int imm);
void xori(riscv_cpu *state, int rd, int rs1, int imm);
void ori(riscv_cpu *state, int rd, int rs1, int imm);
void andi(riscv_cpu *state, int rd, int rs1, int imm);
void slli(riscv_cpu *state, int rd, int rs1, int imm);
void srli(riscv_cpu *state, int rd, int rs1, int imm);
void srai(riscv_cpu *state, int rd, int rs1, uint32_t imm);
void jalr(riscv_cpu *state, int rd, int rs1, uint32_t imm);
int get_previous_word(word *w, riscv_cpu *state, char *memory);
int get_next_word(word *w, riscv_cpu *state, char *memory);
int process_semihosting(riscv_cpu *state, char *memory);

int print_I(uint32_t offset, word *w)
{
    printf("%08x: %s", offset, w->name);
    if(strcmp(w->name, "ebreak"))
    {
        printf("\tx%d, x%d, %d\t// 0x%x\n", w->rd, w->rs1, w->imm, w->imm);
    }
    return 0;
}

int execute_I(word *w, riscv_cpu *state, char *memory)
{
    char *name = w->name;
    uint8_t rd = w->rd;
    uint8_t rs1 = w->rs1;
    int imm_11_0 = w->imm;
    if ((imm_11_0 >> 11) & 1)
    {
        imm_11_0 = imm_11_0 | 0xfffff000;
    }
    
    if (strcmp(name,"addi") == 0)
    {
        addi(state, rd, rs1, imm_11_0);
    }
    else if (strcmp(name,"lb") == 0)
    {
        lb(state, rd, rs1, imm_11_0, memory);
    }
    else if (strcmp(name,"lh") == 0)
    {
        lh(state, rd, rs1, imm_11_0, memory);
    }
    else if (strcmp(name,"lw") == 0)
    {
        lw(state, rd, rs1, imm_11_0, memory);
    }
    else if (strcmp(name,"lbu") == 0)
    {
        lbu(state, rd, rs1, imm_11_0, memory);
    }
    else if (strcmp(name,"lhu") == 0)
    {
        lhu(state, rd, rs1, imm_11_0, memory);
    }
    else if (strcmp(name,"fence") == 0)
    {
        state->pc += 4;
    }
    else if (strcmp(name,"pause") == 0)
    {
        state->pc += 4;
    }
    else if (strcmp(name,"slti") == 0)
    {
        slti(state, rd, rs1, imm_11_0);
    }
    else if (strcmp(name,"sltiu") == 0)
    {
        sltiu(state, rd, rs1, imm_11_0);
    }
    else if (strcmp(name,"xori") == 0)
    {
        xori(state, rd, rs1, imm_11_0);
    }
    else if (strcmp(name,"ori") == 0)
    {
        ori(state, rd, rs1, imm_11_0);
    }
    else if (strcmp(name,"andi") == 0)
    {
        andi(state, rd, rs1, imm_11_0);
    }
    else if (strcmp(name,"slli") == 0)
    {
        slli(state, rd, rs1, imm_11_0);
    }
    else if (strcmp(name,"srli") == 0)
    {
        srli(state, rd, rs1, imm_11_0);
    }
    else if (strcmp(name,"srai") == 0)
    {
        srai(state, rd, rs1, imm_11_0);
    }
    else if (strcmp(name,"jalr") == 0)
    {
        jalr(state, rd, rs1, imm_11_0);
    }
    else if (strcmp(name,"ecall") == 0)
    {
        state->pc += 4;
    }
    else if (strcmp(name,"ebreak") == 0)
    {
        process_semihosting();
        state->pc += 4;
        debug_mode = true;
    }
    else
    {
        printf("error: unknown word named %s\n", w->name);
        return -1;
    }
    return 0;
}

void addi(riscv_cpu *state, int rd, int rs1, int imm)
{
    state->regs[rd] = state->regs[rs1] + imm;
    state->pc += 4;
}

void lb(riscv_cpu *state, int rd, int rs1, int imm, char *memory)
{
    int address = state->regs[rs1] + imm;
    char value = memory[address];
    state->regs[rd] =  value;
    state->pc += 4;
}

void lh(riscv_cpu *state, int rd, int rs1, int imm, char *memory)
{
    int address = state->regs[rs1] + imm;
    int16_t value = (uint8_t) memory[address]
              | (uint8_t) memory[address+1] << 8;
    state->regs[rd] =  value;
    state->pc += 4;
}

void lw(riscv_cpu *state, int rd, int rs1, int imm, char *memory)
{
    int address = state->regs[rs1] + imm;
    int32_t value = (uint8_t) memory[address]
              | (uint8_t) memory[address+1] << 8
              | (uint8_t) memory[address+2] << 16
              | (uint8_t) memory[address+3] << 24;
    state->regs[rd] =  value;
    state->pc += 4;
}

void lbu(riscv_cpu *state, int rd, int rs1, int imm, char *memory)
{
    int address = state->regs[rs1] + imm;
    uint8_t value = memory[address];
    state->regs[rd] =  value;
    state->pc += 4;
}

void lhu(riscv_cpu *state, int rd, int rs1, int imm, char *memory)
{
    int address = state->regs[rs1] + imm;
    uint16_t value = (uint8_t) memory[address]
              | (uint8_t) memory[address+1] << 8;
    state->regs[rd] =  value;
    state->pc += 4;
}

void slti(riscv_cpu *state, int rd, int rs1, int imm)
{
    state->regs[rd] = ((int32_t) state->regs[rs1]) < imm ? 1 : 0;
    state->pc += 4;
}

void sltiu(riscv_cpu *state, int rd, int rs1, int imm)
{
    state->regs[rd] = ((int) state->regs[rs1]) < ((unsigned) imm);
    state->pc += 4;
}

void xori(riscv_cpu *state, int rd, int rs1, int imm)
{
    state->regs[rd] = state->regs[rs1] ^ imm;
    state->pc += 4;
}

void ori(riscv_cpu *state, int rd, int rs1, int imm)
{
    state->regs[rd] = state->regs[rs1] | imm;
    state->pc += 4;
}

void andi(riscv_cpu *state, int rd, int rs1, int imm)
{
    state->regs[rd] = state->regs[rs1] & imm;
    state->pc += 4;
}

void slli(riscv_cpu *state, int rd, int rs1, int imm)
{
    state->regs[rd] = state->regs[rs1] << imm;
    state->pc += 4;
}

void srli(riscv_cpu *state, int rd, int rs1, int imm)
{
    state->regs[rd] = state->regs[rs1] >> imm;
    state->pc += 4;
}

void srai(riscv_cpu *state, int rd, int rs1, uint32_t imm)
{
    state->regs[rd] = ((int32_t ) state->regs[rs1]) >> imm;
    state->pc += 4;
}

void jalr(riscv_cpu *state, int rd, int rs1, uint32_t imm)
{
    uint32_t t = state->pc + 4;
    state->pc = state->regs[rs1] + imm;
    state->regs[rd] = t;
}

int get_previous_word(word *w, riscv_cpu *state, char *memory)
{
    uint32_t bytes = get_bytes_from_memory(memory, state->pc-4);
    if(get_word(w, bytes) != 0) {
        printf("error: previous word is invalid");
        return -1;
    }
    return 0;
}

int get_next_word(word *w, riscv_cpu *state, char *memory)
{
    uint32_t bytes = get_bytes_from_memory(memory, state->pc+4);
    if(get_word(w, bytes) != 0) {
        printf("error: next word is invalid");
        return -1;
    }
    return 0;
}

int process_semihosting(riscv_cpu *state, char *memory)
{
    word *pw = malloc(sizeof(word));
    if (get_previous_word(pw, state, memory) != 0)
    {
        return -1;
    }

    if (strcmp(pw->name, "slli") != 0 || pw->rd != 0 || pw->rs1 != 0 || pw->imm != 0x1f)
    {
        return 0;
    }

    word *nw = malloc(sizeof(word));
    if (get_next_word(nw, state, memory) != 0)
    {
        return -1;
    }

    if (strcmp(nw->name, "srai") != 0 || nw->rd != 0 || nw->rs1 != 0 || nw->imm != 0x7)
    {
        return 0;
    }
    
}
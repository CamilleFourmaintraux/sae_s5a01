int print_I(uint32_t offset, uint32_t word, instruction *insts_I, int size);
int execute_I(uint32_t offset, uint32_t word, instruction *insts_I, int size, riscv_cpu *state, char *memory);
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
void srai(riscv_cpu *state, int rd, int rs1, int imm);
void jalr(riscv_cpu *state, int rd, int rs1, int imm);

int print_I(uint32_t offset, uint32_t word, instruction *insts_I, int size)
{
    uint8_t rd = (word >> 7) & 0x1f;
    uint8_t funct3 = (word >> 12) & 0x7;
    uint8_t rs1 = (word >> 15) & 0x1f;
    int imm_11_0 =    (word >> 20) & 0xfff;
    if ((imm_11_0 >> 11) & 1)
    {
        imm_11_0 = imm_11_0 | 0xfffff000;
    } 
    uint8_t funct7 = (word >> 25) & 0x7f;

    instruction final_inst;
    bool inst_found = false;

    if (size == 1)
    {
        final_inst = insts_I[0];
        inst_found = true;
    }
    instruction f_f3[size];
    if((size = filter(insts_I, size, f_f3, FUNCT_3, funct3)) == 1 && !inst_found)
    {
        final_inst = f_f3[0];
        inst_found = true;
    }
    instruction f_f7[size];
    if((size = filter(f_f3, size, f_f7, FUNCT_7, funct7)) == 1 && !inst_found)
    {
        final_inst = f_f7[0];
        inst_found = true;
    }

    if(!inst_found)
    {
        return -1;
    }

    char *name = final_inst.inst_name;
    printf("%08x: %s", offset, name);
    if(strcmp(name, "ebreak"))
    {
        printf("\tx%d, x%d, %d\t// 0x%x\n", rd, rs1, imm_11_0, imm_11_0);
    }
    return 0;
}

int execute_I(uint32_t offset, uint32_t word, instruction *insts_I, int size, riscv_cpu *state, char *memory)
{
    uint8_t rd =     (word >> 7) & 0x1f;
    uint8_t funct3 = (word >> 12) & 0x7;
    uint8_t rs1 =    (word >> 15) & 0x1f;
    int imm_11_0 =    (word >> 20) & 0xfff;
    if ((imm_11_0 >> 11) & 1)
    {
        // Extension à 32 bits en mettant à 1 les 20 bits de poids fort
        imm_11_0 = imm_11_0 | 0xfffff000;
    } 
    uint8_t funct7 = (word >> 25) & 0x7f;
    instruction final_inst;
    bool inst_found = false;

    if (size == 1)
    {
        final_inst = insts_I[0];
        inst_found = true;
    }
    instruction f_f3[size];
    if((size = filter(insts_I, size, f_f3, FUNCT_3, funct3)) == 1 && !inst_found)
    {
        final_inst = f_f3[0];
        inst_found = true;
    }
    instruction f_f7[size];
    if((size = filter(f_f3, size, f_f7, FUNCT_7, funct7)) == 1 && !inst_found)
    {
        final_inst = f_f7[0];
        inst_found = true;
    }

    if(!inst_found)
    {
        return -1;
    }
    
    char *name = final_inst.inst_name;
    printf("%08x: %s", offset, name);
    if(strcmp(name, "ebreak"))
    {
        printf("\tx%d, x%d, %d\t// 0x%x\n", rd, rs1, imm_11_0, imm_11_0);
    }
    else
    {
        printf("\n");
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
        state->pc += 4;
        debug_mode = true;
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
    char value = memory[address+3];
    printf("read in: rs1 %02x, imm %02x, address %02x\n", rs1, (uint16_t) imm , address);
    printf("value %02x\n", (char) memory[address+3]);
    printf("value %02x %02x %02x %02x \n", (uint8_t) memory[address], (uint8_t) memory[address+1], (uint8_t) memory[address+2], (uint8_t) memory[address+3]);
    state->regs[rd] =  value;
    state->pc += 4;
}

void lh(riscv_cpu *state, int rd, int rs1, int imm, char *memory)
{
    int address = state->regs[rs1] + imm;
    int16_t value = (uint8_t) memory[address]
              | (uint8_t) memory[address+1] << 8;
    printf("read in: rs1 %02x, imm %02x, address %02x\n", rs1, (uint16_t) imm , address);
    printf("value %02x %02x\n", (uint8_t) memory[address], (uint8_t) memory[address+1]);
    printf("value %08x \n", (uint16_t) memory[address]);
    state->regs[rd] =  value;
    state->pc += 4;
}

void lw(riscv_cpu *state, int rd, int rs1, int imm, char *memory)
{
    int address = state->regs[rs1] + imm;
    int32_t value = (uint8_t) memory[address] << 24
                  | (uint8_t) memory[address+1] << 16
                  | (uint8_t) memory[address+2] << 8
                  | (uint8_t) memory[address+3];
    printf("read in: rs1 %02x, imm %02x, address %02x\n", rs1, (uint16_t) imm , address);
    printf("value %02x %02x %02x %02x \n", (uint8_t) memory[address], (uint8_t) memory[address+1], (uint8_t) memory[address+2], (uint8_t) memory[address+3]);
    state->regs[rd] = value;
    state->pc += 4;
}

void lbu(riscv_cpu *state, int rd, int rs1, int imm, char *memory)
{
    int address = state->regs[rs1] + imm;
    int32_t value = (uint8_t) memory[address+3];
    printf("read in: rs1 %02x, imm %02x, address %02x\n", rs1, (uint16_t) imm , address);
    printf("value %02x %02x %02x %02x \n", (uint8_t) memory[address], (uint8_t) memory[address+1], (uint8_t) memory[address+2], (uint8_t) memory[address+3]);
    printf("value %02x \n", (uint8_t) memory[address]);
    state->regs[rd] = value;
    state->pc += 4;
}

void lhu(riscv_cpu *state, int rd, int rs1, int imm, char *memory) {
    int address = state->regs[rs1] + imm;
    uint16_t value = (uint8_t) (memory[address] << 8)
                   | (uint8_t) memory[address+1];
    state->regs[rd] =  value;
    state->pc += 4;
}

void slti(riscv_cpu *state, int rd, int rs1, int imm)
{
    state->regs[rd] = ((int32_t) state->regs[rs1]) < ((signed) imm);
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
    state->regs[rd] = (int) (state->regs[rs1] >> imm);
    state->pc += 4;
}

void srai(riscv_cpu *state, int rd, int rs1, int imm)
{
    state->regs[rd] = (int32_t) (state->regs[rs1] >> imm);
    state->pc += 4;
}

void jalr(riscv_cpu *state, int rd, int rs1, int imm)
{
    state->regs[rd] = state->pc + 4;
    state->pc = state->regs[rs1] + imm;
}
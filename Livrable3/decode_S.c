int print_S(uint32_t offset, uint32_t word, instruction *insts_S, int size);
int execute_S(uint32_t offset, uint32_t word, instruction *insts_S, int size, riscv_cpu *state, char *memory);
void sb(riscv_cpu *state, uint8_t rs1, uint8_t rs2, int16_t imm, char *memory);
void sh(riscv_cpu *state, uint8_t rs1, uint8_t rs2, int16_t imm, char *memory);
void sw(riscv_cpu *state, uint8_t rs1, uint8_t rs2, int16_t imm, char *memory);

int print_S(uint32_t offset, uint32_t word, instruction *insts_S, int size)
{
    uint8_t funct3 = (word >> 12) & 0x7;
    uint8_t rs1 =    (word >> 15) & 0x1f;
    uint8_t rs2 =    (word >> 20) & 0x1f;
    
    uint8_t imm_11_5 = (word >> 25) & 0x7f;
    uint8_t imm_4_0 =  (word >> 7)   & 0x1f;
    int16_t imm = imm_11_5 << 5 | imm_4_0;
    if ((imm >> 11) & 1)
    {
        imm = imm | 0xfffff000;
    }

    instruction final_inst;
    bool inst_found = false;
    if (size == 1)
    {
        final_inst = insts_S[0];
        inst_found = true;
    }
    instruction f_f3[size];
    if((size = filter(insts_S, size, f_f3, FUNCT_3, funct3)) == 1 && !inst_found)
    {
        final_inst = f_f3[0];
        inst_found = true;
    }

    if(!inst_found)
    {
        return -1;
    }

    char *name = final_inst.inst_name;
    printf("%08x: %s\tx%d, x%d, %d\t// 0x%x\n", offset, name, rs1, rs2, imm, imm);
    return 0;
}

int execute_S(uint32_t offset, uint32_t word, instruction *insts_S, int size, riscv_cpu *state, char *memory)
{
    uint8_t funct3 = (word >> 12) & 0x7;
    uint8_t rs1 =    (word >> 15) & 0x1f;
    uint8_t rs2 =    (word >> 20) & 0x1f;

    uint8_t imm_11_5 = (word >> 25) & 0x7f;
    uint8_t imm_4_0 = (word >> 7)   & 0x1f;
    int16_t imm = imm_11_5 << 5 | imm_4_0;
    if ((imm >> 11) & 1)
    {
        imm = imm | 0xfffff000;
    }
    
    instruction final_inst;
    bool inst_found = false;
    if (size == 1)
    {
        final_inst = insts_S[0];
        inst_found = true;
    }
    instruction f_f3[size];
    if((size = filter(insts_S, size, f_f3, FUNCT_3, funct3)) == 1 && !inst_found)
    {
        final_inst = f_f3[0];
        inst_found = true;
    }

    if(!inst_found)
    {
        return -1;
    }

    char *name = final_inst.inst_name;
    printf("%08x: %s\tx%d, x%d, %d\t// 0x%x\n", offset, name, rs1, rs2, imm, imm);
    if (strcmp(name,"sb") == 0)
    {
        sb(state, rs1, rs2, imm, memory);
    }
    else if (strcmp(name,"sh") == 0)
    {
        sh(state, rs1, rs2, imm, memory);
    }
    else if (strcmp(name,"sw") == 0)
    {
        sw(state, rs1, rs2, imm, memory);
    }
    return 0;
}

void sb(riscv_cpu *state, uint8_t rs1, uint8_t rs2, int16_t imm, char *memory)
{
    uint32_t address = state->regs[rs1] + imm;
    memory[address] =  state->regs[rs2] & 0xff;
    state->pc += 4;
}

void sh(riscv_cpu *state, uint8_t rs1, uint8_t rs2, int16_t imm, char *memory)
{
    uint32_t address =  state->regs[rs1] + imm;
    memory[address] =   (state->regs[rs2] >> 8) & 0xff;
    memory[address+1] = state->regs[rs2] & 0xff;
    state->pc += 4;
}

void sw(riscv_cpu *state, uint8_t rs1, uint8_t rs2, int16_t imm, char *memory)
{
    uint32_t address = state->regs[rs1] + imm;
    printf("write in: rs1 %02x, imm %02x, address %02x\n", rs1, (uint16_t) imm , address);
    memory[address] =   (state->regs[rs2] >> 24) & 0xff;
    memory[address+1] = (state->regs[rs2] >> 16) & 0xff;
    memory[address+2] = (state->regs[rs2] >> 8) & 0xff;
    memory[address+3] = (state->regs[rs2]) & 0xff;
    printf("value %02x %02x %02x %02x \n", (uint8_t) memory[address], (uint8_t) memory[address+1], (uint8_t) memory[address+2], (uint8_t) memory[address+3]);
    printf("value %08x \n", state->regs[rs2]);
    state->pc += 4;
}
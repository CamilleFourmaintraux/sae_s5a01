int display_S(word *w)
{
    printf("%s\tx%d, x%d, %d\t// 0x%x\n", w->name, w->rs1, w->rs2, w->imm, w->imm);
    return 0;
}

int execute_S(word *w, riscv_cpu *state, char *memory)
{
    char *name = w->name;
    uint8_t rs1 = w->rs1;
    uint8_t rs2 = w->rs2;
    int16_t imm = w->imm;
    if ((imm >> 11) & 1)
    {
        imm = imm | 0xfffff000;
    }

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
    else
    {
        printf("error: unknown word named %s\n", w->name);
        return -1;
    }
    return 0;
}

void sb(riscv_cpu *state, uint8_t rs1, uint8_t rs2, int16_t imm, char *memory)
{
    uint32_t address = state->regs[rs1] + imm;
    
    switch (address) {
        default:
            memory[address] =  state->regs[rs2] & 0xff;
            break;
        case 0x40000004:
            fprintf(stdout, "%c", state->regs[rs2] & 0xff);
            break;
        case 0x40000008:
            fprintf(stderr, "%c", state->regs[rs2] & 0xff);
            break;
    }

    state->pc += 4;
}

void sh(riscv_cpu *state, uint8_t rs1, uint8_t rs2, int16_t imm, char *memory)
{
    uint32_t address =  state->regs[rs1] + imm;

    switch (address) {
        default:
            memory[address] =  state->regs[rs2] & 0xff;
            break;
        case 0x40000004:
            fprintf(stdout, "%c", state->regs[rs2] & 0xff);
            break;
        case 0x40000008:
            fprintf(stderr, "%c", state->regs[rs2] & 0xff);
            break;
    }
    
    memory[address] =   state->regs[rs2] & 0xff;
    memory[address+1] = (state->regs[rs2] >> 8) & 0xff;
    state->pc += 4;
}

void sw(riscv_cpu *state, uint8_t rs1, uint8_t rs2, int16_t imm, char *memory)
{
    uint32_t address = state->regs[rs1] + imm;
    
    switch (address) {
        default:
            memory[address] =  state->regs[rs2] & 0xff;
            break;
        case 0x40000004:
            fprintf(stdout, "%c", state->regs[rs2] & 0xff);
            break;
        case 0x40000008:
            fprintf(stderr, "%c", state->regs[rs2] & 0xff);
            break;
    }
    memory[address] =   (state->regs[rs2]) & 0xff;
    memory[address+1] = (state->regs[rs2] >> 8) & 0xff;
    memory[address+2] = (state->regs[rs2] >> 16) & 0xff;
    memory[address+3] = (state->regs[rs2] >> 24) & 0xff;
    state->pc += 4;
}
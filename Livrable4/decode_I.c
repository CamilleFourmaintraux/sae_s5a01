int display_I(word *w)
{
    printf("%s", w->name);
    if(strcmp(w->name, "ebreak"))
    {
        printf("\tx%d, x%d, %d\t// 0x%x\n", w->rd, w->rs1, w->imm, w->imm);
    } else {
        printf("\n");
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
        if(process_semihosting(w, state, memory))
        {
            debug_mode = true;
        }
        state->pc += 4;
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
    char value = 0;

    switch (address) {
        default:
            value = memory[address];
            break;
        case 0x40000004:
            break;
        case 0x40000008:
            break;
    }
    
    state->regs[rd] = value;
    state->pc += 4;
}

void lh(riscv_cpu *state, int rd, int rs1, int imm, char *memory)
{
    int address = state->regs[rs1] + imm;
    int16_t value = 0;

    switch (address) {
        default:
            value = (uint8_t) memory[address]
              | (uint8_t) memory[address+1] << 8;
            break;
        case 0x40000004:
            break;
        case 0x40000008:
            break;
    }

    state->regs[rd] =  value;
    state->pc += 4;
}

void lw(riscv_cpu *state, int rd, int rs1, int imm, char *memory)
{
    int address = state->regs[rs1] + imm;
    int32_t value = 0;

    switch (address) {
        default:
            value = (uint8_t) memory[address]
              | (uint8_t) memory[address+1] << 8
              | (uint8_t) memory[address+2] << 16
              | (uint8_t) memory[address+3] << 24;
            break;
        case 0x40000004:
            break;
        case 0x40000008:
            break;
    }

    state->regs[rd] =  value;
    state->pc += 4;
}

void lbu(riscv_cpu *state, int rd, int rs1, int imm, char *memory)
{
    int address = state->regs[rs1] + imm;
    uint8_t value = 0;

    switch (address) {
        default:
            value = (uint8_t) memory[address]
                  | (uint8_t) memory[address+1] << 8;
            break;
        case 0x40000004:
            break;
        case 0x40000008:
            break;
    }

    state->regs[rd] =  value;
    state->pc += 4;
}

void lhu(riscv_cpu *state, int rd, int rs1, int imm, char *memory)
{
    int address = state->regs[rs1] + imm;
    uint16_t value = 0;

    switch (address) {
        default:
            value = (uint8_t) memory[address]
              | (uint8_t) memory[address+1] << 8;
            break;
        case 0x40000004:
            break;
        case 0x40000008:
            break;
    }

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
    state->regs[rd] = ((unsigned) state->regs[rs1]) < ((unsigned) imm);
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

enum semihosting_operations {
    SYS_WRITEC = 0x03,
    SYS_WRITE0 = 0x04,
    TEST_SUCCESS = 0x101,
    TEST_FAIL = 0x102,
};

int process_semihosting(word *w, riscv_cpu *state, char *memory)
{
    word *pw = malloc(sizeof(word));
    get_previous_word(pw, state, memory);
    if (!pw->ready)
    {
        free(pw);
        return -1;
    }

    if (strcmp(pw->name, "slli") != 0 || pw->rd != 0 || pw->rs1 != 0 || pw->imm != 0x1f)
    {
        free(pw);
        return 1;
    }

    word *nw = malloc(sizeof(word));
    get_next_word(nw, state, memory);
    if (!pw->ready)
    {
        free(pw);
        free(nw);
        return -1;
    }

    if (strcmp(nw->name, "srai") != 0 || nw->rd != 0 || nw->rs1 != 0 || nw->imm != 0x407)
    {
        free(pw);
        free(nw);
        return 1;
    }
    

    uint32_t operation = state->regs[10];
    uint32_t parameter = state->regs[11];

    switch (operation) {
        default:
            break;
        case SYS_WRITEC:
        {
            fprintf(stdout, "%c", memory[parameter]);
            break;
        }
        case SYS_WRITE0:
        {
            bool exit = false;
            uint32_t address = parameter;
            while(!exit)
            {
                fprintf(stdout, "%c", memory[address]);
                if (memory[address] == '\0')
                {
                    exit = true;
                }
                address += 1;
            }
            break;
        }
        case TEST_SUCCESS:
        {
            fprintf(stdout, "TEST SUCCESS\n");
            free(w);
            free(pw);
            free(nw);
            free(state);
            exit(0);
        }
        case TEST_FAIL:
        {
            fprintf(stderr, "TEST FAILED : test #%d\n", parameter);
            free(w);
            free(pw);
            free(nw);
            free(state);
            exit(1);
        }
    }
    free(pw);
    free(nw);

    return 0;
}
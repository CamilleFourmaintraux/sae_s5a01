void flw(riscv_cpu *state, int rd, int rs1, int imm, char *memory)
{
    uint32_t address = state->regs[rs1] + imm;
    state->regs[rd] = (float) memory[address];
    state->pc += 4;
}

void fsw(riscv_cpu *state, int rs1, int rs2, int imm, char *memory)
{
    uint32_t address = state->regs[rs1] + imm;
    memory[address] = (float) state->regs[rs2];
    state->pc += 4;
}

void fmadd(riscv_cpu *state, int rd, int rs1, int rs2, int rs3)
{
    float a = state->regs[rs1];
    float b = state->regs[rs2];
    float c = state->regs[rs3];
    state->regs[rd] = (float) (a * b + c);
    state->pc += 4;
}

void fmsub(riscv_cpu *state, int rd, int rs1, int rs2, int rs3)
{
    float a = state->regs[rs1];
    float b = state->regs[rs2];
    float c = state->regs[rs3];
    state->regs[rd] = (float) (a * b - c);
    state->pc += 4;
}

void fnmadd(riscv_cpu *state, int rd, int rs1, int rs2, int rs3)
{
    float a = state->regs[rs1];
    float b = state->regs[rs2];
    float c = state->regs[rs3];
    state->regs[rd] = (-a) * b + c;
    state->pc += 4;
}

void fnmsub(riscv_cpu *state, int rd, int rs1, int rs2, int rs3)
{
    float a = state->regs[rs1];
    float b = state->regs[rs2];
    float c = state->regs[rs3];
    state->regs[rd] = (-a) * b - c;
    state->pc += 4;
}

void fadd(riscv_cpu *state, int rd, int rs1, int rs2)
{
    float a = state->regs[rs1];
    float b = state->regs[rs2];    
    state->regs[rd] = (float) (a + b);
    state->pc += 4;
}

void fsub(riscv_cpu *state, int rd, int rs1, int rs2)
{
    float a = state->regs[rs1];
    float b = state->regs[rs2];    
    state->regs[rd] = (float) (a - b);
    state->pc += 4;
}

void fmul(riscv_cpu *state, int rd, int rs1, int rs2)
{
    float a = state->regs[rs1];
    float b = state->regs[rs2];    
    state->regs[rd] = (float) (a * b);
    state->pc += 4;
}

void fdiv(riscv_cpu *state, int rd, int rs1, int rs2)
{
    float a = state->regs[rs1];
    float b = state->regs[rs2];    
    state->regs[rd] = (float) (a / b);
    state->pc += 4;
}

void fsqrt(riscv_cpu *state, int rd, int rs1)
{
    float a = state->regs[rs1];
    state->regs[rd] = (float) sqrt(a);
    state->pc += 4;
}

void fsgnj(riscv_cpu *state, int rd, int rs1, int rs2)
{
    uint32_t a = state->regs[rs1];
    uint32_t b = state->regs[rs2];
    state->regs[rd] = (float) ((b & 0x80000000) | (a & 0x7fffffff));
    state->pc += 4;
}

void fsgnjn(riscv_cpu *state, int rd, int rs1, int rs2)
{
    uint32_t a = state->regs[rs1];
    uint32_t b = state->regs[rs2];
    state->regs[rd] = (float) (~(b & 0x80000000) | (a & 0x7fffffff));
    state->pc += 4;
}

void fsgnjx(riscv_cpu *state, int rd, int rs1, int rs2)
{
    uint32_t a = state->regs[rs1];
    uint32_t b = state->regs[rs2];
    state->regs[rd] = (float) (((a & 0x80000000) ^ (b & 0x80000000)) | (a & 0x7fffffff));
    state->pc += 4;
}

#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))
#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))


void _fmin(riscv_cpu *state, int rd, int rs1, int rs2)
{
    float a = state->regs[rs1];
    float b = state->regs[rs2];
    state->regs[rd] = (float) (MIN(a, b));
    state->pc += 4;
}

void _fmax(riscv_cpu *state, int rd, int rs1, int rs2)
{
    float a = state->regs[rs1];
    float b = state->regs[rs2];
    state->regs[rd] = (float) (MAX(a, b));
    state->pc += 4;
}

void fcvt_s_w(riscv_cpu *state, int rd, int rs1)
{
    int32_t a = state->regs[rs1];
    state->regs[rd] = (float) (a);
    state->pc += 4;
}

void fcvt_s_wu(riscv_cpu *state, int rd, int rs1)
{
    uint32_t a = state->regs[rs1];
    state->regs[rd] = (float) (a);
    state->pc += 4;
}


void fcvt_w_s(riscv_cpu *state, int rd, int rs1)
{
    state->regs[rd] = (int32_t) state->regs[rs1];
    state->pc += 4;
}

void fcvt_wu_s(riscv_cpu *state, int rd, int rs1)
{
    state->regs[rd] = (uint32_t) state->regs[rs1];
    state->pc += 4;
}

void fmv_x_w(riscv_cpu *state, int rd, int rs1)
{
    state->regs[rd] = *((int*) &state->regs[rs1]);
    state->pc += 4;
}

void fmv_w_x(riscv_cpu *state, int rd, int rs1)
{
    state->regs[rd] = *((float*) &state->regs[rs1]);
    state->pc += 4;
}

void feq(riscv_cpu *state, int rd, int rs1, int rs2)
{
    float a = state->regs[rs1];
    float b = state->regs[rs2];
    if (isnan(a) || isnan(b))
    {
        state->regs[rd] = 0;
    } else {
        state->regs[rd] = a == b ? 1 : 0;
    }
    state->pc += 4;
}

void flt(riscv_cpu *state, int rd, int rs1, int rs2)
{
    float a = state->regs[rs1];
    float b = state->regs[rs2];
    if (isnan(a) || isnan(b))
    {
        state->regs[rd] = 0;
    } else {
        state->regs[rd] = a < b ? 1 : 0;
    }
    state->pc += 4;
}

void fle(riscv_cpu *state, int rd, int rs1, int rs2)
{
    float a = state->regs[rs1];
    float b = state->regs[rs2];
    if (isnan(a) || isnan(b))
    {
        state->regs[rd] = 0;
    } else {
        state->regs[rd] = a <= b ? 1 : 0;
    }
    state->pc += 4;
}

/* void fclass(riscv_cpu *state, int rd, int rs1)
{
    // TODO
} */
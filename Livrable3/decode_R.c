#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdint.h>

void decode_R(uint32_t offset, uint32_t word, instruction *insts_R, int size);
void add(riscv_cpu *state, int rd, int rs1, int rs2);
void slt(riscv_cpu *state, int rd, int rs1, int rs2);
void sltu(riscv_cpu *state, int rd, int rs1, int rs2);
void _and(riscv_cpu *state, int rd, int rs1, int rs2);
void _or(riscv_cpu *state, int rd, int rs1, int rs2);
void _xor(riscv_cpu *state, int rd, int rs1, int rs2);
void sll(riscv_cpu *state, int rd, int rs1, int rs2);
void srl(riscv_cpu *state, int rd, int rs1, int rs2);
void sra(riscv_cpu *state, int rd, int rs1, int rs2);
void sub(riscv_cpu *state, int rd, int rs1, int rs2);


void decode_R(uint32_t offset, uint32_t word, instruction *insts_R, int size)
{
    uint8_t rd = (word >> 7) & 0x1f;
    uint8_t funct3 = (word >> 12) & 0x3;
    uint8_t rs1 = (word >> 15) & 0x1f;
    uint8_t rs2 = (word >> 20) & 0x1f;
    uint8_t funct7 = (word >> 25) & 0x7f;

    instruction final_inst;
    bool inst_found = false;

    if (size == 1)
    {
        final_inst = insts_R[0];
        inst_found = true;
    }

    instruction f_f3[size];
    if((size = filter(insts_R, size, f_f3, FUNCT_3, funct3)) == 1 && !inst_found)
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

    char *name = final_inst.inst_name;
    
    printf("%08x: %s\t\tx%d, x%d, x%d", offset, name, rd, rs1, rs2);
}

void add(riscv_cpu *state, int rd, int rs1, int rs2)
{
    state->regs[rd] = state->regs[rs1] + state->regs[rs2];
}

void slt(riscv_cpu *state, int rd, int rs1, int rs2)
{

    state->regs[rd] = state->regs[rs1] < state->regs[rs2];
}

void sltu(riscv_cpu *state, int rd, int rs1, int rs2)
{

    state->regs[rd] = ((unsigned) state->regs[rs1]) < ((unsigned) state->regs[rs2]);
}

void _and(riscv_cpu *state, int rd, int rs1, int rs2)
{
    state->regs[rd] = state->regs[rs1] & state->regs[rs2];

}

void _or(riscv_cpu *state, int rd, int rs1, int rs2)
{
    state->regs[rd] = state->regs[rs1] | state->regs[rs2];
    
}

void _xor(riscv_cpu *state, int rd, int rs1, int rs2)
{
    state->regs[rd] = state->regs[rs1] ^ state->regs[rs2];

}

void sll(riscv_cpu *state, int rd, int rs1, int rs2)
{
    state->regs[rd] = state->regs[rs1] << state->regs[rs2];
}

void srl(riscv_cpu *state, int rd, int rs1, int rs2)
{
    state->regs[rd] = ((unsigned) state->regs[rs1]) >> ((unsigned) state->regs[rs2]);
}

void sra(riscv_cpu *state, int rd, int rs1, int rs2)
{
    state->regs[rd] = ((signed) state->regs[rs1]) >> ((signed) state->regs[rs2]);
}

void sub(riscv_cpu *state, int rd, int rs1, int rs2)
{
    state->regs[rd] = state->regs[rs1] - state->regs[rs2];
}
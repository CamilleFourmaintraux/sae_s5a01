#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdint.h>

void lui(riscv_cpu *state, int rd, int imm);
void auipc(riscv_cpu *state, int rd, int imm);


void execute_U(uint32_t offset, uint32_t word, instruction *insts_U, int size, riscv_cpu *state);

void execute_U(uint32_t offset, uint32_t word, instruction *insts_U, int size, riscv_cpu *state)
{
    // int rd_array[5];
    // slice_ints(bits, rd_array, 7, 12);
    // uint8_t rd = array_to_int(rd_array, 5);
    uint8_t rd = (word >> 7) & 0x1f;

    // int imm_array[19];
    // slice_ints(bits, imm_array, 12, 31);
    // uint32_t imm = array_to_int(imm_array, 19);
    uint32_t imm = (word >> 12) && 0x7ffff;

    char *name = insts_U->inst_name;

    printf("%08x: %s\t\tx%d, %d\t// 0x%x", offset, name, rd, imm, imm);

    if (strcmp(name,"lui") == 0)
    {
        lui(state, rd, imm);
    }
    else if (strcmp(name,"auipc") == 0)
    {
        auipc(state, rd, imm);
    }
}

void lui(riscv_cpu *state, int rd, int imm)
{
    state->regs[rd] = imm << 12;
    state->pc++;
}

void auipc(riscv_cpu *state, int rd, int imm)
{
    state->regs[rd] = state->pc + (imm << 12);
    state->pc++;
}
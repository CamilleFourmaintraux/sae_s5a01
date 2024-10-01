#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdint.h>

void decode_S(uint32_t offset, uint32_t word, instruction *insts_S, int size);
void sb(riscv_cpu *state, int rs1, int rs2, int imm, char *memory);
void sh(riscv_cpu *state, int rs1, int rs2, int imm, char *memory);
void sw(riscv_cpu *state, int rs1, int rs2, int imm, char *memory);


void decode_S(uint32_t offset, uint32_t word, instruction *insts_S, int size)
{
    uint8_t imm_1 = (word >> 7) & 0x1f;
    uint8_t funct3 = (word >> 12) & 0xef;
    uint8_t rs1 = (word >> 15) & 0x1f;
    uint8_t rs2 = (word >> 20) & 0x1f;
    uint8_t imm_2 = (word >> 25) & 0x7f;

    uint16_t imm = (imm_2 << 5) | imm_1;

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

    char *name = final_inst.inst_name;

    printf("%08x: %s\t\tx%d, x%d, %d\t// 0x%x", offset, name, rs1, rs2, imm, imm);
}

void sb(riscv_cpu *state, int rs1, int rs2, int imm, char *memory)
{
    memory[state->regs[rs1] + imm] = state->regs[rs2] & 0x7f;
}

void sh(riscv_cpu *state, int rs1, int rs2, int imm, char *memory)
{
    memory[state->regs[rs1] + imm] = state->regs[rs2] & 0x7ff;
}

void sw(riscv_cpu *state, int rs1, int rs2, int imm, char *memory)
{
    memory[state->regs[rs1] + imm] = state->regs[rs2];
}
//// rivmul ////

int init_memory(char *memory, const char *binary_file, int size, int *program_size);
void emu_loop(struct riscv_cpu *state, char *memory, uint32_t memory_size);
char **str_split(char *a_str, const char a_delim);
void inthand();

//// instructions ////

void print_instruction(instruction inst);
int filter(instruction *src, int size_src, instruction *dest, int filter, uint8_t val);

//// word ////

uint32_t get_bytes_from_memory(char *memory, uint32_t addr);
int display(word *w);
int execute(word *w, riscv_cpu *state, char *memory);

int init_word(word *w, char *name, int encoding, int8_t rd, uint8_t rs1, uint8_t rs2, int imm);
int get_word(word *w, uint32_t bytes);
int get_word_R(word *w, uint32_t bytes, instruction *insts_R, int size);
int get_word_I(word *w, uint32_t bytes, instruction *insts_I, int size);
int get_word_S_B(word *w, uint32_t bytes, instruction *insts_S, int size);
int get_word_S(word *w, uint32_t bytes, instruction *insts_S, int size);
int get_word_U(word *w, uint32_t bytes, instruction *insts_U);
int get_word_U_J(word *w, uint32_t bytes, instruction *insts_U);
// int get_word_F(word *w, uint32_t bytes, instruction *insts_F, int size);

//// decode_I ////

int display_I(word *w);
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

//// decode_R ////

int display_R(word *w);
int execute_R(word *w, riscv_cpu *state);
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

void _mul(riscv_cpu *state, int rd, int rs1, int rs2);
void mulh(riscv_cpu *state, int rd, int rs1, int rs2);
void mulhsu(riscv_cpu *state, int rd, int rs1, int rs2);
void mulhu(riscv_cpu *state, int rd, int rs1, int rs2);
void _div(riscv_cpu *state, int rd, int rs1, int rs2);
void divu(riscv_cpu *state, int rd, int rs1, int rs2);
void rem(riscv_cpu *state, int rd, int rs1, int rs2);
void remu(riscv_cpu *state, int rd, int rs1, int rs2);

//// decode_S ////

int display_S(word *w);
int execute_S(word *w, riscv_cpu *state, char *memory);
void sb(riscv_cpu *state, uint8_t rs1, uint8_t rs2, int16_t imm, char *memory);
void sh(riscv_cpu *state, uint8_t rs1, uint8_t rs2, int16_t imm, char *memory);
void sw(riscv_cpu *state, uint8_t rs1, uint8_t rs2, int16_t imm, char *memory);

//// decode_U ////

void lui(riscv_cpu *state, int rd, uint32_t imm_31_12);
void auipc(riscv_cpu *state, int rd, uint32_t imm_31_12);

int display_U(word *w);
int execute_U(word *w, riscv_cpu *state);

//// decode_S_B ////

int display_S_B(word *w);
int execute_S_B(word *w, riscv_cpu *state);
void beq(riscv_cpu *state, int rs1, int rs2, int imm);
void bne(riscv_cpu *state, int rs1, int rs2, int imm);
void blt(riscv_cpu *state, int rs1, int rs2, int imm);
void bge(riscv_cpu *state, int rs1, int rs2, int imm);
void bltu(riscv_cpu *state, int rs1, int rs2, int imm);
void bgeu(riscv_cpu *state, int rs1, int rs2, int imm);

//// decode_U_J ////

int display_U_J(word *w);
int execute_U_J(word *w, riscv_cpu *state);
void jal(riscv_cpu *state, int rd, int imm);

//// decode_F ////

void flw(riscv_cpu *state, int rd, int rs1, int imm, char *memory);
void fsw(riscv_cpu *state, int rs1, int rs2, int imm, char *memory);

void fmadd(riscv_cpu *state, int rd, int rs1, int rs2, int rs3);
void fmsub(riscv_cpu *state, int rd, int rs1, int rs2, int rs3);
void fnmadd(riscv_cpu *state, int rd, int rs1, int rs2, int rs3);
void fnmsub(riscv_cpu *state, int rd, int rs1, int rs2, int rs3);
void fadd(riscv_cpu *state, int rd, int rs1, int rs2);
void fsub(riscv_cpu *state, int rd, int rs1, int rs2);
void fmul(riscv_cpu *state, int rd, int rs1, int rs2);
void fdiv(riscv_cpu *state, int rd, int rs1, int rs2);
void fsgnj(riscv_cpu *state, int rd, int rs1, int rs2);
void fsgnjn(riscv_cpu *state, int rd, int rs1, int rs2);
void fsgnjx(riscv_cpu *state, int rd, int rs1, int rs2);
void _fmin(riscv_cpu *state, int rd, int rs1, int rs2);
void _fmax(riscv_cpu *state, int rd, int rs1, int rs2);
void feq(riscv_cpu *state, int rd, int rs1, int rs2);
void flt(riscv_cpu *state, int rd, int rs1, int rs2);
void fle(riscv_cpu *state, int rd, int rs1, int rs2);

void fsqrt(riscv_cpu *state, int rd, int rs1);
void fcvt_s_w(riscv_cpu *state, int rd, int rs1);
void fcvt_s_wu(riscv_cpu *state, int rd, int rs1);
void fcvt_w_s(riscv_cpu *state, int rd, int rs1);
void fcvt_wu_s(riscv_cpu *state, int rd, int rs1);
void fmv_x_w(riscv_cpu *state, int rd, int rs1);
void fmv_w_x(riscv_cpu *state, int rd, int rs1);
/* void fclass(riscv_cpu *state, int rd, int rs1); */
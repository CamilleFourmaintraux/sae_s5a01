typedef struct word
{
    char *name;
    int encoding;
    int8_t rd;
    uint8_t funct3;
    uint8_t rs1;
    uint8_t rs2;
    uint8_t funct7;
    int32_t imm;
} word;

int init_word(word *w, char *name, int encoding, int8_t rd, uint8_t funct3, uint8_t funct7, uint8_t rs1, uint8_t rs2, int imm);
int get_word(word *w, uint32_t bytes);
int get_word_R(word *w, uint32_t bytes, instruction *insts_R, int size);
int get_word_I(word *w, uint32_t bytes, instruction *insts_I, int size);
int get_word_S_B(word *w, uint32_t bytes, instruction *insts_S, int size);
int get_word_S(word *w, uint32_t bytes, instruction *insts_S, int size);
int get_word_U(word *w, uint32_t bytes, instruction *insts_U, int size);
int get_word_U_J(word *w, uint32_t bytes, instruction *insts_U, int size);


enum encoding
{
    I = 0,
    R = 1,
    S = 2,
    U = 3,
    S_B = 4,
    U_J = 5
};

int init_word(word *w, char *name, int encoding, int8_t rd, uint8_t funct3, uint8_t funct7, uint8_t rs1, uint8_t rs2, int imm)
{
    if (!w)
    {
        perror("error while allocating memory for word");
        return -1;
    }
    w->name = name;
    w->encoding = I;
    w->rd = rd;
    w->funct3 = funct3;
    w->funct7 = funct7;
    w->rs1 = rs1;
    w->rs2 = rs2;
    w->imm = imm;
    return 0;
}

int get_word(word *w, uint32_t bytes)
{
    uint8_t opcode_val = bytes & 0x7f;

    // get instructions list by opcode
    instruction filtered_insts[SIZE_INSTS];
    int size = filter(insts, SIZE_INSTS, filtered_insts, OPCODE, opcode_val);

    // vérifier si instruction existe
    if (!size)
    {
        // Si ce n'est pas le cas : message d'erreur et debug mode
        printf("execution_error: This word isn't an instruction\n");
        return 1;
    }
    else
    {
        int error = 0;
        char *et = filtered_insts[0].encoding_type;
        if (strcmp(et, "R") == 0)
        {
            error = get_word_R(w, bytes, filtered_insts, size);
        }
        else if (strcmp(et, "I") == 0)
        {
            error = get_word_I(w, bytes, filtered_insts, size);
        }
        else if (strcmp(et, "S") == 0)
        {
            error = get_word_S(w, bytes, filtered_insts, size);
        }
        else if (strcmp(et, "U") == 0)
        {
            error = get_word_U(w, bytes, filtered_insts, size);
        }
        else if (strcmp(et, "S_B") == 0)
        {
            error = get_word_S_B(w, bytes, filtered_insts, size);
        }
        else if (strcmp(et, "U_J") == 0)
        {
            error = get_word_U_J(w, bytes, filtered_insts, size);
        }

        if (error)
        {
            // Si ce n'est pas le cas : message d'erreur et debug mode
            printf("execution_error: This word isn't an instruction\n");
            return 1;
        }
    }
    return 0;
}

int get_word_R(word *w, uint32_t word, instruction *insts_R, int size)
{
    uint8_t rd =     (word >> 7) & 0x1f;
    uint8_t funct3 = (word >> 12) & 0x7;
    uint8_t rs1 =    (word >> 15) & 0x1f;
    uint8_t rs2 =    (word >> 20) & 0x1f;
    uint8_t funct7 = (word >> 25) & 0x7f;
    instruction final_inst;
    bool inst_found = false;
    if (size == 1)
    {
        final_inst = insts_R[0];
        inst_found = true;
    }
    instruction f_f3[size];
    if ((size = filter(insts_R, size, f_f3, FUNCT_3, funct3)) == 1 && !inst_found)
    {
        final_inst = f_f3[0];
        inst_found = true;
    }
    instruction f_f7[size];
    if ((size = filter(f_f3, size, f_f7, FUNCT_7, funct7)) == 1 && !inst_found)
    {
        final_inst = f_f7[0];
        inst_found = true;
    }

    if(!inst_found)
    {
        return -1;
    }
    
    char *name = final_inst.inst_name;
    if (init_word(w, name, R, rd, funct3, funct7, rs1, rs2, 0) != 0)
    {
        perror("Error while getting word with encoding R");
        return -1;
    }
    return 0;
}

int get_word_I(word *w, uint32_t bytes, instruction *insts_I, int size)
{
    uint8_t rd =      (bytes >> 7) & 0x1f;
    uint8_t funct3 =  (bytes >> 12) & 0x7;
    uint8_t rs1 =     (bytes >> 15) & 0x1f;
    int imm_11_0 =    (bytes >> 20) & 0xfff;
    if ((imm_11_0 >> 11) & 1)
    {
        imm_11_0 = imm_11_0 | 0xfffff000;
    } 
    uint8_t funct7 =  (bytes >> 25) & 0x7f;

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
    if (init_word(w, name, I, rd, funct3, funct7, rs1, 0, imm_11_0) != 0)
    {
        perror("Error while getting word with encoding I");
        return -1;
    }
    return 0;
}

int get_word_S_B(word *w, uint32_t bytes, instruction *insts_S, int size)
{
    uint8_t funct3 =   (bytes >> 12) & 0x7;
    uint8_t rs1 =      (bytes >> 15) & 0x1f;
    uint8_t rs2 =      (bytes >> 20) & 0x1f;
    
    uint8_t imm_11  =  (bytes >> 7) & 0x1;
    uint8_t imm_1_4 =  (bytes >> 8) & 0xf;
    uint8_t imm_5_10 = (bytes >> 25) & 0x3f;
    uint8_t imm_12 =   (bytes >> 31) & 0x1;
    int32_t imm = imm_1_4 << 1 | imm_5_10 << 5 | imm_11 << 11 | imm_12 << 12;
    if ((imm >> 12) & 1)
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
    if (init_word(w, name, S_B, 0, funct3, 0, rs1, rs2, imm) != 0)
    {
        perror("Error while getting word with encoding S_B");
        return -1;
    }
    return 0;
}

int get_word_S(word *w, uint32_t bytes, instruction *insts_S, int size)
{
    uint8_t funct3 =   (bytes >> 12) & 0x7;
    uint8_t rs1 =      (bytes >> 15) & 0x1f;
    uint8_t rs2 =      (bytes >> 20) & 0x1f;
    uint8_t imm_11_5 = (bytes >> 25) & 0x7f;
    uint8_t imm_4_0 =  (bytes >> 7)   & 0x1f;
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
    if (init_word(w, name, S, 0, funct3, 0, rs1, rs2, imm) != 0)
    {
        perror("Error while getting word with encoding S");
        return -1;
    }
    return 0;
}

int get_word_U(word *w, uint32_t bytes, instruction *insts_U, int size)
{
    uint8_t rd =        (bytes >> 7) & 0x1f;
    uint32_t imm_31_12 = bytes & 0xfffff000;
    char *name = insts_U->inst_name;
    if (init_word(w, name, U, rd, 0, 0, 0, 0, imm_31_12) != 0)
    {
        perror("Error while getting word with encoding U");
        return -1;
    }
    return 0;
}

int get_word_U_J(word *w, uint32_t bytes, instruction *insts_U, int size)
{
    uint8_t rd =         (bytes >> 7) & 0x1f;
    uint32_t imm_19_12 = (bytes >> 12) & 0xff;
    uint32_t imm_11 =    (bytes >> 20) & 0x1;
    uint32_t imm_10_1 =  (bytes >> 21) & 0x3ff;
    uint32_t imm_20 =    (bytes >> 31) & 0x1;
    int imm = imm_20 << 20 | imm_19_12 << 12 | imm_11 << 11 | imm_10_1 << 1 | 0x0;
    char *name = insts_U->inst_name;
    if (init_word(w, name, U, rd, 0, 0, 0, 0, imm) != 0)
    {
        perror("Error while getting word with encoding U_J");
        return -1;
    }
    return 0;
}
/*
 * reverse.c - Mini MIPS Disassembler
 *
 * Reads a file of 32-bit hex machine-code words and prints
 * the corresponding MIPS assembly mnemonics.
 *
 * Supported instructions:
 *   R-type: add (opcode 0, funct 32), sub (opcode 0, funct 34)
 *   I-type: addi (opcode 8), lw (opcode 35), sw (opcode 43)
 *
 * Supported registers:
 *   $zero (0), $t0 (8), $t1 (9), $t2 (10), $s0 (16), $s1 (17)
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct {
    char inst[10];
    int  code;
    int  functionCode;
} Instructions;

typedef struct {
    char reg[10];
    int  address;       
} RegTable;

Instructions instr[5] = {
    { "add",  0,  32 },
    { "sub",  0,  34 },
    { "addi", 8,  -1 },
    { "lw",   35, -1 },
    { "sw",   43, -1 }
};

RegTable registers[5] = {
    { "$t0",   8  },
    { "$t1",   9  },
    { "$t2",   10 },
    { "$s0",   16 },
    { "$s1",   17 }
};

#define NUM_INSTR  5
#define NUM_REGS   5

const char *getRegName(int num) {
    int i;
    if (num == 0)
        return "$0";
    for (i = 0; i < NUM_REGS; i++) {
        if (registers[i].address == num)
            return registers[i].reg;
    }
    return "$?";
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char  line[256];
    unsigned int word;
    int   opcode, rs, rt, rd, funct;
    int16_t imm;
    int   i, found;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: cannot open file '%s'\n", argv[1]);
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {

        if (sscanf(line, " %x", &word) != 1)
            continue;
		
        opcode = (word >> 26) & 0x3F;

        if (opcode == 0) {
            rs    = (word >> 21) & 0x1F;
            rt    = (word >> 16) & 0x1F;
            rd    = (word >> 11) & 0x1F;
            funct =  word        & 0x3F;

            found = 0;
            for (i = 0; i < NUM_INSTR; i++) {
                if (instr[i].code == 0 &&
                    instr[i].functionCode == funct) {
                    printf("%s %s, %s, %s\n",
                           instr[i].inst,
                           getRegName(rd),
                           getRegName(rs),
                           getRegName(rt));
                    found = 1;
                    break;
                }
            }
            if (!found)
                printf("Unknown R-type instruction (funct=%d)\n", funct);

        } else {

            rs  = (word >> 21) & 0x1F;
            rt  = (word >> 16) & 0x1F;
            imm = (int16_t)(word & 0xFFFF);  
			found = 0;
            for (i = 0; i < NUM_INSTR; i++) {
                if (instr[i].code == opcode) {
                    if (opcode == 35 || opcode == 43) {
                        printf("%s %s, %d(%s)\n",
                               instr[i].inst,
                               getRegName(rt),
                               (int)imm,
                               getRegName(rs));
                    } else {
                        printf("%s %s, %s, %d\n",
                               instr[i].inst,
                               getRegName(rt),
                               getRegName(rs),
                               (int)imm);
                    }
                    found = 1;
                    break;
                }
            }
            if (!found)
                printf("Unknown I-type instruction (opcode=%d)\n", opcode);
        }
    }

    fclose(fp);
    return 0;
}

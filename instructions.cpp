#include "instructions.hpp"

instruction process::decode_instr(uint32_t code) {
    uint8_t opcode = code & 0x7F;

    if(opcode == 0x37) return LUI;
    if(opcode == 0x17) return AUIPC;
    if(opcode == 0x6F) return JAL;
    if(opcode == 0x67) return JALR;
    if(opcode == 0x63) {
        uint8_t funct3 = (code >> 12) & 0b111;

        if(funct3 == 0b000) return BEQ;
        if(funct3 == 0b001) return BNE;
        if(funct3 == 0b100) return BLT;
        if(funct3 == 0b101) return BGE;
        if(funct3 == 0b110) return BLTU;
        if(funct3 == 0b111) return BGEU;
        return ERROR;
    }
    if(opcode == 0x03) {
        uint8_t funct3 = (code >> 12) & 0b111;

        if(funct3 == 0b000) return LB;
        if(funct3 == 0b001) return LH;
        if(funct3 == 0b010) return LW;
        if(funct3 == 0b100) return LBU;
        if(funct3 == 0b101) return LHU;
        return ERROR;
    }
    if(opcode == 0x23) {
        uint8_t funct3 = (code >> 12) & 0b111;

        if(funct3 == 0b000) return SB;
        if(funct3 == 0b001) return SH;
        if(funct3 == 0b010) return SW;
        return ERROR;
    }
    if(opcode == 0x13) {
        uint32_t funct3 = (code >> 12) & 0b111;

        if(funct3 == 0b000) return ADDI;
        if(funct3 == 0b010) return SLTI;
        if(funct3 == 0b011) return SLTIU;
        if(funct3 == 0b100) return XORI;
        if(funct3 == 0b110) return ORI;
        if(funct3 == 0b111) return ANDI;
        if(funct3 == 0b001) return SLLI;
        uint8_t funct7 = (code >> 25) & 0x7F;
        if(funct3 == 0b101) {
            if(funct7 == 0x00) return SRLI;
            if(funct7 == 0x20) return SRAI;
        }
        return ERROR;
    }
    if(opcode == 0x33) {
        uint8_t funct3 = (code >> 12) & 0b111;
        uint8_t funct7 = (code >> 25) & 0x7F;

        if(funct3 == 0b000) {
            if(funct7 == 0x00) return ADD;
            if(funct7 == 0x01) return MUL;
            if(funct7 == 0x20) return SUB;
        }
        if(funct3 == 0b001) {
            if(funct7 == 0x00) return SLL;
            if(funct7 == 0x01) return MULH;
        }
        if(funct3 == 0b010) {
            if(funct7 == 0x00) return SLT;
            if(funct7 == 0x01) return MULHSU;
        }
        if(funct3 == 0b011) {
            if(funct7 == 0x00) return SLTU;
            if(funct7 == 0x01) return MULHU;
        }
        if(funct3 == 0b100) {
            if(funct7 == 0x00) return XOR;
            if(funct7 == 0x01) return DIV;
        }
        if(funct3 == 0b101) {
            if(funct7 == 0x00) return SRL;
            if(funct7 == 0x01) return DIVU;
            if(funct7 == 0x20) return SRA;
        }
        if(funct3 == 0b110) {
            if(funct7 == 0x00) return OR;
            if(funct7 == 0x01) return REM;
        }
        if(funct3 == 0b111) {
            if(funct7 == 0x00) return AND;
            if(funct7 == 0x01) return REMU;
        }
        return ERROR;
    }
    if(opcode == 0x73) {
        uint8_t imm = (code >> 20) & 0x7FF;

        if(imm == 0x000) return ECALL;
        if(imm == 0x001) return EBREAK;
        return ERROR;
    }
    return ERROR;
}

uint32_t process::sign_extend(uint32_t val, size_t bits) {
    if(bits == 32) return val & 0xFFFFFFFF;
    uint32_t gr_bit = ((uint32_t)1 << (bits - 1));

    if(val & gr_bit) {
        uint32_t gr_bits = ~(((uint32_t)1 << bits) - 1);
        return val | gr_bits;
    }
    return val & (((uint32_t)1 << bits) - 1);
}

void process::lui(uint32_t code) {
    uint32_t imm = code & ~((1 << 12) - 1);
    uint32_t rd = (code >> 7) & 0x1F;

    if(rd != 0)
        x[rd] = imm;
    pc += 4; 
}

void process::auipc(uint32_t code) {
    uint32_t imm = code & ~((1 << 12) - 1);
    uint32_t rd = (code >> 7) & 0x1F;

    if(rd != 0)
        x[rd] = imm + pc;
    pc += 4;
}

void process::jal(uint32_t code) {
    uint32_t rd = (code >> 7) & 0x1F;
    uint32_t imm = ((code >> 31) & 0x1) << 20 |
                   ((code >> 21) & 0x3FF) << 1 |
                   ((code >> 20) & 0x1) << 11 |
                   ((code >> 12) & 0xFF) << 12;

    if(rd != 0)
        x[rd] = pc + 4;
    pc = pc + sign_extend(imm, 21);
}

void process::jalr(uint32_t code) {
    uint32_t rd = (code >> 7) & 0x1F;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t imm = code >> 20;

    uint32_t temp = (x[rs1] + sign_extend(imm, 12)) & ~1;
    if(rd != 0)
        x[rd] = pc + 4;
    pc = temp;
}

void process::beq(uint32_t code) {
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rs2 = (code >> 20) & 0x1F;
    uint32_t imm = ((code >> 31) & 0x1) << 12 |
                   ((code >> 25) & 0x3F) << 5  |
                   ((code >> 8)  & 0xF)  << 1  |
                   ((code >> 7)  & 0x1)  << 11;

    if(x[rs1] == x[rs2])
        pc += sign_extend(imm, 13);
    else
        pc += 4;
}

void process::bne(uint32_t code) {
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rs2 = (code >> 20) & 0x1F;
    uint32_t imm = ((code >> 31) & 0x1) << 12 |
                   ((code >> 25) & 0x3F) << 5  |
                   ((code >> 8)  & 0xF)  << 1  |
                   ((code >> 7)  & 0x1)  << 11;

    if(x[rs1] != x[rs2])
        pc += sign_extend(imm, 13);
    else   
        pc += 4;
}

void process::blt(uint32_t code) {
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rs2 = (code >> 20) & 0x1F;
    uint32_t imm = ((code >> 31) & 0x1) << 12 |
                   ((code >> 25) & 0x3F) << 5  |
                   ((code >> 8)  & 0xF)  << 1  |
                   ((code >> 7)  & 0x1)  << 11;

    if((int32_t)x[rs1] < (int32_t)x[rs2])
        pc += sign_extend(imm, 13);
    else
        pc += 4;
}

void process::bge(uint32_t code) {
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rs2 = (code >> 20) & 0x1F;
    uint32_t imm = ((code >> 31) & 0x1) << 12 |
                   ((code >> 25) & 0x3F) << 5  |
                   ((code >> 8)  & 0xF)  << 1  |
                   ((code >> 7)  & 0x1)  << 11;

    if((int32_t)x[rs1] >= (int32_t)x[rs2])
        pc += sign_extend(imm, 13);
    else
        pc += 4;
}

void process::bltu(uint32_t code) {
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rs2 = (code >> 20) & 0x1F;
    uint32_t imm = ((code >> 31) & 0x1) << 12 |
                   ((code >> 25) & 0x3F) << 5  |
                   ((code >> 8)  & 0xF)  << 1  |
                   ((code >> 7)  & 0x1)  << 11;

    if(x[rs1] < x[rs2])
        pc += sign_extend(imm, 13);
    else
        pc += 4;
}

void process::bgeu(uint32_t code) {
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rs2 = (code >> 20) & 0x1F;

    uint32_t imm = ((code >> 31) & 0x1) << 12 |
                   ((code >> 25) & 0x3F) << 5  |
                   ((code >> 8)  & 0xF)  << 1  |
                   ((code >> 7)  & 0x1)  << 11;

    if(x[rs1] >= x[rs2])
        pc += sign_extend(imm, 13);
    else
        pc += 4;
}

void process::lb(uint32_t code) {
    uint32_t imm = code >> 20;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    uint32_t addr = x[rs1] + sign_extend(imm, 12);
    uint8_t byte = Cache.read(RAM, addr, 1, false);
    if(rd != 0)
        x[rd] = sign_extend(byte, 8);
    pc += 4;
}

void process::lh(uint32_t code) {
    uint32_t imm = code >> 20;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    uint32_t addr = x[rs1] + sign_extend(imm, 12);
    uint16_t half = Cache.read(RAM, addr, 2, false);
    if(rd != 0)
        x[rd] = sign_extend(half, 16);
    pc += 4;
}

void process::lw(uint32_t code) {
    uint32_t imm = code >> 20;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    uint32_t addr = x[rs1] + sign_extend(imm, 12);
    uint32_t word = Cache.read(RAM, addr, 4, false);
    if(rd != 0)
        x[rd] = sign_extend(word, 32);
    pc += 4;
}

void process::lbu(uint32_t code) {
    uint32_t imm = code >> 20;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    uint32_t addr = x[rs1] + sign_extend(imm, 12);
    if(rd != 0)
        x[rd] = Cache.read(RAM, addr, 1, false);
    pc += 4;
}

void process::lhu(uint32_t code) {
    uint32_t imm = code >> 20;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    uint32_t addr = x[rs1] + sign_extend(imm, 12);
    if(rd != 0)
        x[rd] = Cache.read(RAM, addr, 2, false);
    pc += 4;
}

void process::sb(uint32_t code) {
    uint32_t imm = ((code >> 25) << 5) + ((code >> 7) & 0x1F);
    uint32_t rs2 = (code >> 20) & 0x1F;
    uint32_t rs1 = (code >> 15) & 0x1F;

    uint32_t addr = x[rs1] + sign_extend(imm, 12);
    uint8_t byte = x[rs2] & 0xFF;
    Cache.write(RAM, addr, 1, byte);
    pc += 4;
}

void process::sh(uint32_t code) {
    uint32_t imm = ((code >> 25) << 5) + ((code >> 7) & 0x1F);
    uint32_t rs2 = (code >> 20) & 0x1F;
    uint32_t rs1 = (code >> 15) & 0x1F;

    uint32_t addr = x[rs1] + sign_extend(imm, 12);
    uint16_t half = x[rs2] & 0xFFFF;
    Cache.write(RAM, addr, 2, half);
    pc += 4;
}

void process::sw(uint32_t code) {
    uint32_t imm = ((code >> 25) << 5) + ((code >> 7) & 0x1F);
    uint32_t rs2 = (code >> 20) & 0x1F;
    uint32_t rs1 = (code >> 15) & 0x1F;
    
    uint32_t addr = x[rs1] + sign_extend(imm, 12);
    uint32_t word = x[rs2] & 0xFFFFFFFF;
    Cache.write(RAM, addr, 4, word);
    pc += 4;
}

void process::addi(uint32_t code) {
    uint32_t imm = (code >> 20) & 0xFFF;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    if(rd != 0)
        x[rd] = x[rs1] + sign_extend(imm, 12);
    pc += 4;
}

void process::slti(uint32_t code) {
    uint32_t imm = code >> 20;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;
    
    if(rd != 0) {
        if((int32_t)x[rs1] < (int32_t)sign_extend(imm, 12))
            x[rd] = 1;
        else
            x[rd] = 0;
    }
    pc += 4;
}

void process::sltiu(uint32_t code) {
    uint32_t imm = code >> 20;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    if(rd != 0) {
        if(x[rs1] < sign_extend(imm, 12))
            x[rd] = 1;
        else
            x[rd] = 0;
    }
    pc += 4;
}

void process::xori(uint32_t code) {
    uint32_t imm = code >> 20;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    if(rd != 0)
        x[rd] = x[rs1] ^ sign_extend(imm, 12);
    pc += 4;
}

void process::ori(uint32_t code) {
    uint32_t imm = code >> 20;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    if(rd != 0)
        x[rd] = x[rs1] | sign_extend(imm, 12);
    pc += 4;
}

void process::andi(uint32_t code) {
    uint32_t imm = code >> 20;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    if(rd != 0)
        x[rd] = x[rs1] & sign_extend(imm, 12);
    pc += 4;
}

void process::slli(uint32_t code) {
    uint32_t shamt = (code >> 20) & 0x1F;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    if(rd != 0)
        x[rd] = x[rs1] << shamt;
    pc += 4;
}

void process::srli(uint32_t code) {
    uint32_t shamt = (code >> 20) & 0x1F;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    if(rd != 0)
        x[rd] = x[rs1] >> shamt;
    pc += 4;
}

void process::srai(uint32_t code) {
    uint32_t shamt = (code >> 20) & 0x1F;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    if(rd != 0)
        x[rd] = (int32_t)x[rs1] >> shamt;
    pc += 4;
}

void process::add(uint32_t code) {
    uint32_t rs2 = (code >> 20) & 0x1F;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;
    
    if(rd != 0)
        x[rd] = (uint32_t)(x[rs1] + x[rs2]);
    pc += 4;
}

void process::mul(uint32_t code) {
    uint32_t rs2 = (code >> 20) & 0x1F;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    if(rd != 0)
        x[rd] = (uint32_t)(((uint64_t)x[rs1] * (uint64_t)x[rs2]) & 0xFFFFFFFF);
    pc += 4;
}

void process::sub(uint32_t code) {
    uint32_t rs2 = (code >> 20) & 0x1F;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    if(rd != 0)
        x[rd] = (uint32_t)(x[rs1] - x[rs2]);
    pc += 4;
}

void process::sll(uint32_t code) {
    uint32_t rs2 = (code >> 20) & 0x1F;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    if(rd != 0)
        x[rd] = x[rs1] << (x[rs2] & 0x1F);
    pc += 4;
}

void process::mulh(uint32_t code) {
    uint32_t rs2 = (code >> 20) & 0x1F;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    if(rd != 0)
        x[rd] = (((int64_t)(int32_t)x[rs1] * (int64_t)(int32_t)x[rs2]) >> 32) & 0xFFFFFFFF;
    pc += 4;
}

void process::slt(uint32_t code) {
    uint32_t rs2 = (code >> 20) & 0x1F;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    if(rd != 0) {
        if((int32_t)x[rs1] < (int32_t)x[rs2])
            x[rd] = 1;
        else
            x[rd] = 0;
    }
    pc += 4;
}

void process::mulhsu(uint32_t code) {
    uint32_t rs2 = (code >> 20) & 0x1F;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    if(rd != 0)
        x[rd] = (((int64_t)(int32_t)x[rs1] * (int64_t)x[rs2]) >> 32) & 0xFFFFFFFF;
    pc += 4;
}

void process::sltu(uint32_t code) {
    uint32_t rs2 = (code >> 20) & 0x1F;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    if(rd != 0) {
        if(x[rs1] < x[rs2])
            x[rd] = 1;
        else
            x[rd] = 0;
    }
    pc += 4;
}

void process::mulhu(uint32_t code) {
    uint32_t rs2 = (code >> 20) & 0x1F;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    if(rd != 0)
        x[rd] = (((uint64_t)x[rs1] * (uint64_t)x[rs2]) >> 32) & 0xFFFFFFFF;
    pc += 4;
}

void process::xor_(uint32_t code) {
    uint32_t rs2 = (code >> 20) & 0x1F;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    if(rd != 0)
        x[rd] = x[rs1] ^ x[rs2];
    pc += 4;
}

void process::div(uint32_t code) {
    uint32_t rs2 = (code >> 20) & 0x1F;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    int32_t s_rs1 = (int32_t)x[rs1];
    int32_t s_rs2 = (int32_t)x[rs2];
    if(rd != 0) {
        if(s_rs2 == 0)
            x[rd] = (uint32_t)(-1);
        else if(s_rs1 == INT32_MIN && s_rs2 == -1)
            x[rd] = (uint32_t)INT32_MIN;
        else
            x[rd] = (uint32_t)(s_rs1 / s_rs2);
    }
    pc += 4;
}

void process::srl(uint32_t code) {
    uint32_t rs2 = (code >> 20) & 0x1F;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    if(rd != 0)
        x[rd] = x[rs1] >> (x[rs2] & 0x1F);
    pc += 4;
}

void process::divu(uint32_t code) {
    uint32_t rs2 = (code >> 20) & 0x1F;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    if(rd != 0) {
        if(x[rs2] == 0)
            x[rd] = (uint32_t)(-1);
        else
            x[rd] = x[rs1] / x[rs2];
    }
    pc += 4;
}

void process::sra(uint32_t code) {
    uint32_t rs2 = (code >> 20) & 0x1F;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    if(rd != 0)
        x[rd] = (int32_t)x[rs1] >> (x[rs2] & 0x1F);
    pc += 4;
}

void process::or_(uint32_t code) {
    uint32_t rs2 = (code >> 20) & 0x1F;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    if(rd != 0)
        x[rd] = x[rs1] | x[rs2];
    pc += 4;
}

void process::rem(uint32_t code) {
    uint32_t rs2 = (code >> 20) & 0x1F;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    int32_t s_rs1 = (int32_t)x[rs1];
    int32_t s_rs2 = (int32_t)x[rs2];

    if(rd != 0) {
        if(s_rs2 == 0)
            x[rd] = (uint32_t)s_rs1;
        else if(s_rs1 == INT32_MIN && s_rs2 == -1)
            x[rd] = 0;
        else
            x[rd] = (uint32_t)(s_rs1 % s_rs2);        
    }
    pc += 4;
}

void process::and_(uint32_t code) {
    uint32_t rs2 = (code >> 20) & 0x1F;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    if(rd != 0)
        x[rd] = x[rs1] & x[rs2];
    pc += 4;
}

void process::remu(uint32_t code) {
    uint32_t rs2 = (code >> 20) & 0x1F;
    uint32_t rs1 = (code >> 15) & 0x1F;
    uint32_t rd = (code >> 7) & 0x1F;

    if(rd != 0) {
        if(x[rs2] == 0)
            x[rd] = x[rs1];
        else
            x[rd] = x[rs1] % x[rs2];
    }
    pc += 4;
}


bool process::follow_instruction() {
    uint32_t instr_code = Cache.read(RAM, pc, 4, true);

    instruction instr = decode_instr(instr_code);

    if(instr == LUI)    lui(instr_code);
    if(instr == AUIPC)  auipc(instr_code);
    if(instr == JAL)    jal(instr_code);
    if(instr == JALR)   jalr(instr_code);
    if(instr == BEQ)    beq(instr_code);
    if(instr == BNE)    bne(instr_code);
    if(instr == BLT)    blt(instr_code);
    if(instr == BGE)    bge(instr_code);
    if(instr == BLTU)   bltu(instr_code);
    if(instr == BGEU)   bgeu(instr_code);
    if(instr == LB)     lb(instr_code);
    if(instr == LH)     lh(instr_code);
    if(instr == LW)     lw(instr_code);
    if(instr == LBU)    lbu(instr_code);
    if(instr == LHU)    lhu(instr_code);
    if(instr == SB)     sb(instr_code);
    if(instr == SH)     sh(instr_code);
    if(instr == SW)     sw(instr_code);
    if(instr == ADDI)   addi(instr_code);
    if(instr == SLTI)   slti(instr_code);
    if(instr == SLTIU)  sltiu(instr_code);
    if(instr == XORI)   xori(instr_code);
    if(instr == ORI)    ori(instr_code);
    if(instr == ANDI)   andi(instr_code);
    if(instr == SLLI)   slli(instr_code);
    if(instr == SRLI)   srli(instr_code);
    if(instr == SRAI)   srai(instr_code);
    if(instr == ADD)    add(instr_code);
    if(instr == SUB)    sub(instr_code);
    if(instr == SLL)    sll(instr_code);
    if(instr == SLT)    slt(instr_code);
    if(instr == SLTU)   sltu(instr_code);
    if(instr == XOR)    xor_(instr_code);
    if(instr == SRL)    srl(instr_code);
    if(instr == SRA)    sra(instr_code);
    if(instr == OR)     or_(instr_code);
    if(instr == AND)    and_(instr_code);
    if(instr == MUL)    mul(instr_code);
    if(instr == MULH)   mulh(instr_code);
    if(instr == MULHSU) mulhsu(instr_code);
    if(instr == MULHU)  mulhu(instr_code);
    if(instr == DIV)    div(instr_code);
    if(instr == DIVU)   divu(instr_code);
    if(instr == REM)    rem(instr_code);
    if(instr == REMU)   remu(instr_code);

    if(instr == ECALL)  return false;
    if(instr == EBREAK) return false;

    if(instr == ERROR)  return false;

    return true;
}

void process::emulate_process() {
    uint32_t end_addr = x[1];

    do{
        if(pc == end_addr) break;

    } while(follow_instruction());
    flush_cache();
}

void process::flush_cache() {
    for(uint32_t i = 0; i < CACHE_LINE_COUNT; i++) {
        for(uint32_t way = 0; way < CACHE_WAY; way++) {
            Cache.clear_cache_line(RAM, i << CACHE_OFFSET_LEN, way);
        }
    }
}
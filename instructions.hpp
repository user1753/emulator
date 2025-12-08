#ifndef INSTRUCTIONS_HPP
#define INSTRUCTIONS_HPP

#include "cache.hpp"
#include "memory.hpp"

enum instruction {LUI, AUIPC, JAL, JALR, BEQ, BNE, BLT, BGE, BLTU, BGEU, 
      LB, LH, LW, LBU, LHU, SB, SH, SW,
      ADDI, SLTI, SLTIU, XORI, ORI, ANDI, SLLI, SRLI, SRAI,
      ADD, SUB, SLL, SLT, SLTU, XOR, SRL, SRA, OR, AND,
      MUL, MULH, MULHSU, MULHU, DIV, DIVU, REM, REMU,
      ECALL, EBREAK, ERROR};

struct process {
      memory& RAM;
      cache& Cache;
      uint32_t pc;
      std::vector<uint32_t> x;

      process(memory& mem, cache& c, uint32_t reg[], uint32_t pc = 0) : RAM(mem), Cache(c), pc(pc), x(std::vector<uint32_t>(32)) {
            for(int i = 0; i < 32; i++) 
                  x[i] = reg[i];
      }

      instruction decode_instr(uint32_t code);
      uint32_t sign_extend(uint32_t val, size_t bits);
      void lui(uint32_t code);
      void auipc(uint32_t code);
      void jal(uint32_t code);
      void jalr(uint32_t code);
      void beq(uint32_t code);
      void bne(uint32_t code);
      void blt(uint32_t code);
      void bge(uint32_t code);
      void bltu(uint32_t code);
      void bgeu(uint32_t code);
      void lb(uint32_t code);
      void lh(uint32_t code);
      void lw(uint32_t code);
      void lbu(uint32_t code);
      void lhu(uint32_t code);
      void sb(uint32_t code);
      void sh(uint32_t code);
      void sw(uint32_t code);
      void addi(uint32_t code);
      void slti(uint32_t code);
      void sltiu(uint32_t code);
      void xori(uint32_t code);
      void ori(uint32_t code);
      void andi(uint32_t code);
      void slli(uint32_t code);
      void srli(uint32_t code);
      void srai(uint32_t code);
      void add(uint32_t code);
      void mul(uint32_t code);
      void sub(uint32_t code);
      void sll(uint32_t code);
      void mulh(uint32_t code);
      void slt(uint32_t code);
      void mulhsu(uint32_t code);
      void sltu(uint32_t code);
      void mulhu(uint32_t code);
      void xor_(uint32_t code);
      void div(uint32_t code);
      void srl(uint32_t code);
      void divu(uint32_t code);
      void sra(uint32_t code);
      void or_(uint32_t code);
      void rem(uint32_t code);
      void and_(uint32_t code);
      void remu(uint32_t code);

      bool follow_instruction();
      void emulate_process();
      void flush_cache();
};
#endif
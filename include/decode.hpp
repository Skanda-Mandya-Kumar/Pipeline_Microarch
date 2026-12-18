#pragma once
#include "isa.hpp"
inline U sext(U x,unsigned n){U s=U(1)<<(n-1);return (x^s)-s;}
inline Ins decode(U w){unsigned op=w&127,rd=(w>>7)&31,f=(w>>12)&7,a=(w>>15)&31,b=(w>>20)&31,g=w>>25;U imm=sext(w>>20,12);
if(w==0x00100073)return {Op::HALT};
if(op==0x33){if(g==1&&f==0)return {Op::MUL,rd,a,b};if(g==32&&f==0)return {Op::SUB,rd,a,b};if(g==32&&f==5)return {Op::SRA,rd,a,b};if(g==0){Op ops[]={Op::ADD,Op::SLL,Op::SLT,Op::SLTU,Op::XOR,Op::SRL,Op::OR,Op::AND};return {ops[f],rd,a,b};}}
if(op==0x13){Op ops[]={Op::ADDI,Op::SLLI,Op::SLTI,Op::SLTIU,Op::XORI,Op::SRLI,Op::ORI,Op::ANDI};if(f==1&&g!=0)throw std::runtime_error("illegal shift");if(f==5&&g!=0&&g!=32)throw std::runtime_error("illegal shift");return {f==5&&g==32?Op::SRAI:ops[f],rd,a,0,(f==1||f==5)?U(b):imm};}
if(op==3&&f==2)return {Op::LW,rd,a,0,imm};
if(op==0x23&&f==2)return {Op::SW,0,a,b,sext(((w>>25)<<5)|rd,12)};
if(op==0x63&&f!=2&&f!=3){Op ops[]={Op::BEQ,Op::BNE,Op::BEQ,Op::BEQ,Op::BLT,Op::BGE,Op::BLTU,Op::BGEU};return {ops[f],0,a,b,sext(((w>>31)<<12)|(((w>>7)&1)<<11)|(((w>>25)&63)<<5)|(((w>>8)&15)<<1),13)};}
if(op==0x6f)return {Op::JAL,rd,0,0,sext(((w>>31)<<20)|(((w>>12)&255)<<12)|(((w>>20)&1)<<11)|(((w>>21)&1023)<<1),21)};
if(op==0x67&&f==0)return {Op::JALR,rd,a,0,imm};
if(op==0x37||op==0x17)return {op==0x37?Op::LUI:Op::AUIPC,rd,0,0,w&0xfffff000u};
throw std::runtime_error("unsupported instruction");}

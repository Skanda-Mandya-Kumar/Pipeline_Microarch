#pragma once
#include <cstdint>
#include <stdexcept>
using U=std::uint32_t;
enum class Op{ADD,SUB,AND,OR,XOR,SLL,SRL,SRA,SLT,SLTU,ADDI,LW,SW,BEQ,BNE,BLT,BGE,BLTU,BGEU,JAL,JALR,LUI,AUIPC,MUL,ANDI,ORI,XORI,SLTI,SLTIU,SLLI,SRLI,SRAI,HALT};
struct Ins{Op op;unsigned rd=0,a=0,b=0;U imm=0;};
inline bool load(Ins i){return i.op==Op::LW;}
inline bool store(Ins i){return i.op==Op::SW;}
inline bool branch(Ins i){return i.op>=Op::BEQ&&i.op<=Op::JALR;}
inline bool writes(Ins i){return i.rd&&!store(i)&&!(i.op>=Op::BEQ&&i.op<=Op::BGEU)&&i.op!=Op::HALT;}
inline bool uses_a(Ins i){return i.op!=Op::LUI&&i.op!=Op::AUIPC&&i.op!=Op::JAL&&i.op!=Op::HALT;}
inline bool uses_b(Ins i){return i.op<=Op::SLTU||store(i)||(i.op>=Op::BEQ&&i.op<=Op::BGEU)||i.op==Op::MUL;}
inline bool less_signed(U a,U b){return (a^0x80000000u)<(b^0x80000000u);}
struct Result{U value=0,next=0,address=0,data=0;};
inline Result execute(Ins i,U pc,U a,U b){Result r;r.next=pc+4;switch(i.op){
case Op::ADD:r.value=a+b;break;case Op::SUB:r.value=a-b;break;case Op::AND:r.value=a&b;break;case Op::OR:r.value=a|b;break;case Op::XOR:r.value=a^b;break;case Op::SLL:r.value=a<<(b&31);break;case Op::SRL:r.value=a>>(b&31);break;case Op::SRA:{unsigned n=b&31;r.value=a>>n;if(n&&(a>>31))r.value|=~U(0)<<(32-n);break;}case Op::SLT:r.value=less_signed(a,b);break;case Op::SLTU:r.value=a<b;break;case Op::ADDI:r.value=a+i.imm;break;case Op::LW:case Op::SW:r.address=a+i.imm;r.data=b;break;
case Op::BEQ:if(a==b)r.next=pc+i.imm;break;case Op::BNE:if(a!=b)r.next=pc+i.imm;break;case Op::BLT:if(less_signed(a,b))r.next=pc+i.imm;break;case Op::BGE:if(!less_signed(a,b))r.next=pc+i.imm;break;case Op::BLTU:if(a<b)r.next=pc+i.imm;break;case Op::BGEU:if(a>=b)r.next=pc+i.imm;break;case Op::JAL:r.value=pc+4;r.next=pc+i.imm;break;case Op::JALR:r.value=pc+4;r.next=(a+i.imm)&~U(1);break;case Op::LUI:r.value=i.imm;break;case Op::AUIPC:r.value=pc+i.imm;break;case Op::MUL:r.value=a*b;break;case Op::ANDI:r.value=a&i.imm;break;case Op::ORI:r.value=a|i.imm;break;case Op::XORI:r.value=a^i.imm;break;case Op::SLTI:r.value=less_signed(a,i.imm);break;case Op::SLTIU:r.value=a<i.imm;break;case Op::SLLI:r.value=a<<(i.imm&31);break;case Op::SRLI:r.value=a>>(i.imm&31);break;case Op::SRAI:{unsigned n=i.imm&31;r.value=a>>n;if(n&&(a>>31))r.value|=~U(0)<<(32-n);break;}case Op::HALT:break;}return r;}

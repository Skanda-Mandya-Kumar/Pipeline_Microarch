#pragma once
#include "isa.hpp"
#include <array>
struct Predictor{std::array<unsigned,256> counters{};unsigned history=0;bool gshare=true;Predictor(){counters.fill(1);}unsigned index(U pc)const{return ((pc>>2)^(gshare?history:0))&255;}bool taken(unsigned i)const{return counters[i]>=2;}void train(unsigned i,bool t){auto&c=counters[i];if(t&&c<3)c++;if(!t&&c)c--;history=((history<<1)|unsigned(t))&255;}U predict(Ins i,U pc,unsigned idx)const{if(i.op==Op::JAL)return pc+i.imm;if(i.op==Op::JALR)return pc+4;return branch(i)&&taken(idx)?pc+i.imm:pc+4;}};

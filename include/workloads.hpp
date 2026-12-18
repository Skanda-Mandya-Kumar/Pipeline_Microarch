#pragma once
#include "memory.hpp"
inline Program demo(){return {{Op::ADDI,1,0,0,5},{Op::ADDI,2,0,0,0},{Op::ADD,2,2,1},{Op::ADDI,1,1,0,U(-1)},{Op::BNE,0,1,0,U(-8)},{Op::SW,0,0,2,64},{Op::LW,3,0,0,64},{Op::ADD,4,3,2},{Op::HALT}};}
inline Program independent(){return {{Op::ADDI,1,0,0,7},{Op::MUL,2,1,1},{Op::ADD,3,2,1},{Op::ADDI,4,0,0,9},{Op::ADD,5,4,4},{Op::HALT}};}

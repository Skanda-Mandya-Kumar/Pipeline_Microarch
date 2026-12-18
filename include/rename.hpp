#pragma once
#include "isa.hpp"
#include <array>
#include <deque>
#include <vector>
struct Rename{std::array<unsigned,32> rat{},rrat{};std::deque<unsigned> free;std::vector<U> values;std::vector<bool> ready;explicit Rename(unsigned n=128):values(n),ready(n,true){if(n<33)throw std::invalid_argument("physical registers");for(unsigned i=0;i<32;i++)rat[i]=rrat[i]=i;for(unsigned i=32;i<n;i++)free.push_back(i);}
unsigned allocate(unsigned rd){if(!rd)return 0;if(free.empty())throw std::logic_error("free list empty");auto p=free.front();free.pop_front();rat[rd]=p;ready[p]=false;return p;}
void commit(unsigned rd,unsigned p){if(rd){free.push_back(rrat[rd]);rrat[rd]=p;}}
void undo(unsigned rd,unsigned old,unsigned p){if(rd){rat[rd]=old;free.push_front(p);ready[p]=true;}}
void complete(unsigned p,U v){if(p){values[p]=v;ready[p]=true;}}
std::array<U,32> architectural()const{std::array<U,32> r{};for(unsigned i=1;i<32;i++)r[i]=values[rrat[i]];return r;}};

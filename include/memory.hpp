#pragma once
#include "isa.hpp"
#include <map>
#include <vector>
struct Memory{std::map<U,U> words;U read(U a)const{if(a&3)throw std::runtime_error("unaligned word");auto i=words.find(a);return i==words.end()?0:i->second;}void write(U a,U v){if(a&3)throw std::runtime_error("unaligned word");words[a]=v;}};
using Program=std::vector<Ins>;
inline Ins fetch(const Program&p,U pc){if((pc&3)||pc/4>=p.size())throw std::runtime_error("invalid PC");return p[pc/4];}

#pragma once
#include "isa.hpp"
#include <vector>
#include <optional>
struct BTB{struct Entry{U pc=0,target=0;bool valid=false;};std::vector<Entry> table;explicit BTB(unsigned n=256):table(n){if(!n)throw std::invalid_argument("BTB size");}std::optional<U> lookup(U pc)const{auto e=table[(pc>>2)%table.size()];if(e.valid&&e.pc==pc)return e.target;return {};}void train(U pc,U target){table[(pc>>2)%table.size()]={pc,target,true};}};

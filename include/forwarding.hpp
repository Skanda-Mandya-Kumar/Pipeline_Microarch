#pragma once
#include "isa.hpp"
#include <optional>
struct Bypass{unsigned rd;U value;bool ready;};
inline U operand(unsigned reg,U original,std::optional<Bypass> younger,std::optional<Bypass> older,bool&forwarded){if(!reg)return 0;for(auto b:{younger,older})if(b&&b->rd==reg){if(!b->ready)throw std::logic_error("unresolved dependency");forwarded=true;return b->value;}return original;}
inline bool load_use(Ins producer,Ins consumer){return load(producer)&&producer.rd&&((uses_a(consumer)&&consumer.a==producer.rd)||(uses_b(consumer)&&consumer.b==producer.rd));}

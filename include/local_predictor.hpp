#pragma once
#include "isa.hpp"
#include <array>
struct LocalPredictor{std::array<unsigned,256> history{},pattern{},chooser{};LocalPredictor(){pattern.fill(1);chooser.fill(1);}unsigned index(U pc)const{return history[(pc>>2)&255];}bool predict(unsigned idx)const{return pattern[idx]>=2;}static void adjust(unsigned&c,bool t){if(t&&c<3)c++;if(!t&&c)c--;}void train(U pc,unsigned idx,bool taken,bool global){auto local=predict(idx);if(local!=global)adjust(chooser[(pc>>2)&255],local==taken);adjust(pattern[idx],taken);auto&h=history[(pc>>2)&255];h=((h<<1)|unsigned(taken))&255;}bool choose_local(U pc)const{return chooser[(pc>>2)&255]>=2;}};

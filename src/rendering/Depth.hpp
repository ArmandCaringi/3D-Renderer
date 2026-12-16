#ifndef DEPTH_HPP
#define DEPTH_HPP

#include "Comparison.hpp"

struct DepthState {
	Comparison comparison;
    bool writeEnabled;

    DepthState(Comparison c = Comparison::Greater,
    	bool wE = true) : 
        comparison(c), writeEnabled(wE) {}
};


#endif

#pragma once
#include <random>

//RNG
inline std::mt19937 rng{std::random_device{}()};

inline int rand_int(int l, int h) { //inclusive on both sides
    std::uniform_int_distribution<int> d(l,h);
    return d(rng);
}

//GLOBALS
const int pool_size = 3;
const int pool_count = 5;
const int max_tile_stack = 3; //dont change this...xD

//GLOBAL GRAPH
const int cols = 3, colsize = 5; // pls have at least 2 columns and size above 1, bitte 🙏 (otherwise it explodes)
const int nodes = cols*colsize + (cols-1)*(colsize-1); // ! - mustnt exceed 1000
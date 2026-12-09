#pragma once
#include <vector>

using std::vector;

// GLOBAL BOARD
extern const vector<vector<int>> board;

//DIRECTION HELPER (clockwise from the top)
enum Direction : int {
    T, TR, BR, B, BL, TL
};

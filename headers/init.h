#pragma once
#include <vector>

using std::vector;

//init
vector<int> init_token_bag(vector<int> tilecounts);
vector<vector<int>> init_token_board(int pools, vector<int> &token_bag);
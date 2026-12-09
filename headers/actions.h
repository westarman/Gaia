#pragma once
#include "tiles.h"

//actions
vector<int> select_token_pool(vector<vector<int>> &token_board, vector<int> &token_bag, int select);
void place_token(int token, int node, vector<Tile> &status);
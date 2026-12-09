#pragma once
#include "tiles.h"

//scoring
vector<int> tree_score(vector<Tile> &status);
vector<int> mountain_score(vector<Tile> &status);
int building_score(vector<Tile> &status);
int fields_score(vector<Tile> &status);
int river_score(vector<Tile> &status);
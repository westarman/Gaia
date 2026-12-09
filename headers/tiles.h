#pragma once
#include <vector>
#include <string>
#include "globals.h"

using std::vector, std::string;


//TOKENS
enum Token : int {
    Building, Fields, Grass, Mountain, Trunk, Water
};

const vector<string> token_types = {"BUI", "FIE", "GRA", "MOU", "TRU", "WAT"};
const vector<int> token_counts = {15,19,19,23,21,23};


//TILE STATES
enum State : int {
    Empty, River, Field, Bush, Building1, Building2,
    Trunk1, Trunk2, Tree2, Tree3, Mountain1, Mountain2, Mountain3
};

const vector<string> tile_states = {
    "empty", "river", "field", "bush", "building1", "building2", 
    "trunk1", "trunk2", "tree2", "tree3", "mountain1", "mountain2", "mountain3" 
};

//TILE STRUCTURE
struct Tile {
    bool animal = false;
    bool spirit = false;
    vector<int> stack = vector<int>(max_tile_stack, -1); // {-1,-1,-1} from left to right is bottom to top
    int state_id();
};

int skim_top(Tile t);
int read_type(vector<int> stack);
void placement_mask(int token, vector<Tile> &status, vector<int> &mask);

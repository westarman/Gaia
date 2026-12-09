#include <cassert>
#include "actions.h"

// removes the 'select' pool and restocks the board from the bag
vector<int> select_token_pool(vector<vector<int>> &token_board, vector<int> &token_bag, int select) {
    vector<int> pool = token_board[select];
    token_board[select].clear();
    for(int i = 0; i < pool_size && !token_bag.empty(); i++) {
        token_board[select].push_back(token_bag.back());
        token_bag.pop_back();
    } 
    return pool;
}

// needs mask for invalid placement in the decision matrix?
void place_token(int token, int node, vector<Tile> &status) {
    for(int i = 0; i < max_tile_stack; i++) {
        if(status[node].stack[i]==-1) { status[node].stack[i]=token; return; }
    }
    string error = "failed to place token " + token_types[token] + " at node " + std::to_string(node) + '\n';
    assert(false && error.c_str());
}
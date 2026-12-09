#include <algorithm>
#include "actions.h"
#include "init.h"

// initializes the token bag
vector<int> init_token_bag(vector<int> tilecounts) {
    vector<int> bag;
    for(int i = 0; i < tilecounts.size(); i++) {
        for(int j = 0; j < tilecounts[i]; j++) bag.push_back(i);   
    }
    shuffle(bag.begin(), bag.end(), rng);
    return bag;
}

// initializes the token board
vector<vector<int>> init_token_board(int pools, vector<int> &token_bag) {
    vector<vector<int>> token_board(pools);
    for(int i = 0; i < pools; i++) {
        select_token_pool(token_board, token_bag, i);
    }
    return token_board;
}
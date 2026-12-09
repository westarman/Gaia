#include <algorithm>
#include "tiles.h"

int Tile::state_id() { return read_type(stack); };

// returns the top most token of the tile stack
int skim_top(Tile t) { 
    if(t.stack[0] == -1) return -1;
    for(int i = 1; i < t.stack.size(); i++) {
        if(t.stack[i] == -1) {
            return t.stack[i-1];
        } 
    }
    return t.stack.back();
}

//this is very inefficient hahhah
int read_type(vector<int> stack) { 
    vector<int> tile;

    tile = {-1,-1,-1};
    if(stack == tile) return State::Empty;

    tile = {Token::Water,-1,-1};
    if(stack == tile) return State::River;

    tile = {Token::Fields,-1,-1};
    if(stack == tile) return State::Field;

    tile = {Token::Grass,-1,-1};
    if(stack == tile) return State::Bush;

    tile = {Token::Trunk,-1,-1};
    if(stack == tile) return State::Trunk1;

    tile = {Token::Building,-1,-1};
    if(stack == tile) return State::Building1;

    tile = {Token::Mountain,-1,-1};
    if(stack == tile) return State::Mountain1;

    tile = {Token::Trunk,Token::Grass,-1};
    if(stack == tile) return State::Tree2;

    tile = {Token::Trunk,Token::Trunk,-1};
    if(stack == tile) return State::Trunk2;
    
    tile = {Token::Trunk,Token::Building,-1};
    if(stack == tile) return State::Building2;
    tile = {Token::Building,Token::Building,-1};
    if(stack == tile) return State::Building2;
    tile = {Token::Mountain,Token::Building,-1};
    if(stack == tile) return State::Building2;

    tile = {Token::Mountain,Token::Mountain,-1};
    if(stack == tile) return State::Mountain2;

    tile = {Token::Trunk,Token::Trunk,Token::Grass};
    if(stack == tile) return State::Tree3;

    tile = {Token::Mountain,Token::Mountain,Token::Mountain};
    if(stack == tile) return State::Mountain3;

    return 0;
}

// returns mask for valid token placement, mask needs proper size, but doesnt need to be fresh
void placement_mask(int token, vector<Tile> &status, vector<int> &mask) {
    fill(mask.begin(),mask.end(),0);
    for(int i = 0; i < nodes; i++) {
        
        vector<int> non_stackable = {Token::Fields, Token::Water, Token::Grass};
        if(find(non_stackable.begin(), non_stackable.end(), status[i].stack[0]) != non_stackable.end()) continue;

        if(status[i].animal || status[i].spirit) continue; //theres an anchor present
        if(status[i].stack[0] == -1) { mask[i] = 1; continue; } //stack is empty
        if(status[i].stack[2] != -1) continue; //stack is full

        switch(token) {
            
            case Token::Building: {
                if(status[i].stack[1] != -1) break;

                vector<int> allowed = {Token::Mountain, Token::Building, Token::Trunk, -1};
                if(find(allowed.begin(), allowed.end(), skim_top(status[i])) != allowed.end()) mask[i] = 1;

                break;
            }

            case Token::Fields: 
                if(status[i].stack[0] == -1) mask[i] = 1;
                break;
            
            case Token::Grass: 
                if(skim_top(status[i]) == Token::Trunk) mask[i] = 1;
                break;
            
            case Token::Mountain: {
                if(skim_top(status[i]) == Token::Mountain) mask[i] = 1;
                break;
            }
            
            case Token::Trunk: 
                if(status[i].stack[1] != -1) break;
                if(skim_top(status[i]) == Token::Trunk) mask[i] = 1;
                break;
            
            case Token::Water: 
                if(status[i].stack[0] == -1) mask[i] = 1;
                break;
        }
    }
}

#pragma once
#include <vector>
#include <string>
#include "tiles.h"


using std::vector;
using std::string;

//ANIMAL STRUCTURE
struct Animal { // the shape is limited to one hex and its neighbors
    int uses = 0;
    vector<int> score;
    string name = "";

    int anchor; // -1 if middle
    int middle; // middle tile type
    vector<int> neighbors = vector<int>(6);
    vector<int> placement = vector<int>(nodes,0);
};

void update_anchor_positions (Animal &card, vector<Tile> &status, int node);

//ANIMALS
extern Animal Gecko, Shrew, Flamingo, Meerkat, Raccoon, Warthog, Ladybug, Frog, Koala, Duck, Bat, Fish, Squirrel, Otter, FennecFox,
              Rabbit, Alligator, MantaRay, Wolf, Parrot, Penguin, Peacock, ArcticFox, Kingfisher, Falcon, Alpaca, Panther, Raven,
              BrownBear, ArcticMonkey, Hedgehog, Bumblebee;
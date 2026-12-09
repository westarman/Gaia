 Inventory:
 - 4 boards
 - 2 board types
 - 120 tokens (23 water, 23 mountains, 21 trunks, 19 foilage, 19 wheat, 15 cities) <- 6 tile types
 - 32 animal cards
 - 10 spirit cards + TRex?

 Mechanics:
 - assemble graph? boards DONE
 - animal deck and pool DONE <- pool is just the first x elements of the bag
 - token bag and board DONE
 - picking tokens DONE
 - picking animals <- once, before placing tokens (wait what about when completing animals and freeing a slot?) 
 - placing tokens DONE 
 - placing animals DONE <- 2D matrix of nodes and animals
 - finishing animal cards DONE
 - ending condition DONE
 - scoring boards DONE
 - simulator


Board: DONE
- probably best a graph due to hexagons?
- we need stacking? (max is 3)
- size is 23 tiles (3 columns of 5 and 2 columns of 4, they alternate) <- board A
- graph represented as a neighborhood vector, we make a constructor, for now its just a rigid alternating grid (idk how to do very dynamic one)
0: 0,1,2
1: 0,3
2: 0,3
3: 1,2,0
- the model might need negative edges to perserve directional order!
- separate hex status struct for each tile (vector of Hexes)


Valid hexes: DONE
- all 6 singles
- 2 trunks, 1 trunk and 1 foilage, 2 trunks and 1 foilage (order!)
- 2 mountains, 3 mountains
- 1 city on top of either city,mountain,trunk
- hex states: 6 single states, 6 double states, 2 triple states

Animal cards: DONE
- ow boy, how da hell are we gonna do this??
- the cards and their points are easy, the problem is the habitat shape...
- like putting these shapes as input for the model could be tricky, but the animal pieces as anchor points might be promising
- claudes idea is to not worry about giving the model the shape but just raw data we compute like tile count, anchor, tile types etc.
  this is lightweight and could work...but additionally we then need to provide the model with actual matches
- points vector, uses so far, tile type counts, 
- the action to pick an available animal card is done right after picking the token pool, see animal placing below as its a similar decision organization
- the issue im still having is how exactly do we store and represent the shapes of cards? i could do it the lazy way by not making it too dynamic, and constrain it to 1 hex and its neighbors...<- i did this
- the non-middle anchor cards are making problems when rechecking already existing valid placement tiles

Animal matching: DONE
- to do this we need to revaluate the board at each token placement, and give cards their current available anchors as well as 'tiles_left' to score the closest one (the one that requires the least amount of tiles)
- for the model decision for animal placement we give it a 2D matrix of [node positions x animal cards] with a skip added to node (mask each animal card)
- uuu i made a nice animal struct and realized the rotations easily fallout by just shifting the neigbor vector 6 times
- to get all the possible anchor position and how close they are to completing the shape, we can keep track of all tile types positions on a seperate vector as a sort of look up.

Scoring: DONE
- just make the scoring for all tile rules at the end
- maybe make the incremental scoring as well? <- this is not done...

Singleplayer:
- ~~printout token pools, card pool, your cards, board~~ DONE
- ~~choose token pool, place token, pick animal, place animal command~~ DONE
- ~~view valid anchor and token placements~~ DONE
- ~~deliminator line (add maybe turn x)~~ DONE
- adjust settings as per the soloplay rules (token & card discharge, less pools...)
- make the mainmenu settings decision

TODO:
- ~~make negative edges for board~~ DONE
- counter for each animals how many are completed and where
- ~~place token function~~ DONE
- ~~what happens when one completes an animal~~ DONE
- ~~make scoring for tile board~~ DONE
- ~~token stack to tile type converter~~ DONE
- add type count left in the bag as an input
- add printouts for view orders
- ~~help order~~ DONE
- ~~maybe i make a type to stack converter?~~ DONE
- make some more test boards for tile scoring
- init_game should reset the game, rather than just append players (cuz one usually forgets to clear the game after it finished)

BUGS:
- theres additional padding with long scores on cards (the ones with 5 or more scores)
- theres a index out of bounds for selecting tokens (pressing 6 crashes)
- the progress bar for the simulator crashes if testing less than 100 games
- check field scoring, apparently it has a bug?
- also river scoring might have a bug with loops? 

SEPARATE FRONTEND FROM THE ENGINE:
- ~~need a turn timer and seperate states for players~~ DONE
- ~~random agent~~ DONE
- ~~simulation environment~~ DONE
- agents to solo play
- ~~reorganize files~~ DONE
- fragment frontend.cpp and organize into a proper structure 

RL:
- input <- 23 node states, 5 cards, 5 card slots and (5 pools then 3-0 tokens)
- output <- token order, place token 3 nodes, skip or anchor
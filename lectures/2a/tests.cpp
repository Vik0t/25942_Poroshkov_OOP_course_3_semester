#include "game.hpp"
#include <cassert>

int main() {
    Factory f;
    Matrix matrix;
    Game game({"cooperate", "defect", "mirror"}, f, matrix);
    game.step();
    assert(game.moves == "CDC" && game.total == Score({3,9,3}));
    game.step();
    assert(game.moves == "CDD" && game.total == Score({3,14,8}));
    Game next({"team", "grudge", "defect"}, f, matrix);
    next.step();
    next.step();
    assert(next.moves == "CCD");
    next.step();
    assert(next.moves == "CDD");
    next.step();
    assert(next.moves == "DDD");
    assert(triples(3).size() == 1 && triples(6).size() == 20);
    assert(matrix.points("CCC") == Score({7,7,7}));
    assert(matrix.points("DDD") == Score({1,1,1}));
}

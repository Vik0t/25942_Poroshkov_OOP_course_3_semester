#include "life.hpp"
#include <cassert>

int main() {
    Life line(5, 5, "Blinker", Rule());
    line.add(-1, 0);
    line.add(0, 0);
    line.add(1, 0);
    line.tick();
    assert(line.alive(0, 4) && line.alive(0, 1) && !line.alive(1, 0));
    line.tick();
    assert(line.alive(4, 0) && line.alive(1, 0) && line.generation == 2);
    Life seeds(6, 6, "Seeds", Rule("B2/S"));
    seeds.add(1, 1);
    seeds.add(2, 1);
    seeds.tick();
    assert(seeds.alive(1, 2) && !seeds.alive(1, 1));
    Life block(5, 5, "Block", Rule());
    for (int x = 0; x < 2; ++x) {
        block.add(x, 0);
        block.add(x, 1);
    }
    block.tick(10);
    assert(block.alive(0, 0) && block.alive(1, 1) && !block.alive(0, 2));
    try {
        Rule invalid("B33/S2");
        assert(false);
    } catch (const std::invalid_argument&) {}
}

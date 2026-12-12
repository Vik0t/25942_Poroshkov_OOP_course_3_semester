#pragma once
#include "strategy.hpp"
#include <array>
#include <vector>

using Score = std::array<long long, 3>;
using Names = std::array<std::string, 3>;

class Matrix {
    Score values[8] = {
        {7,7,7}, {3,3,9}, {3,9,3}, {0,5,5},
        {9,3,3}, {5,0,5}, {5,5,0}, {1,1,1}
    };

public:
    void load(const std::string& path) {
        std::ifstream file;
        file.exceptions(std::ios::failbit | std::ios::badbit);
        file.open(path);
        for (Score& row : values) {
            for (long long& value : row) {
                int points;
                file >> points;
                value = points;
            }
        }
    }

    Score points(const std::string& moves) const {
        int index = 0;
        for (char move : moves) {
            index = index * 2 + (move == 'D');
        }
        return values[index];
    }
};

class Game {
    std::unique_ptr<Strategy> players[3];
    Matrix matrix;

public:
    Score total = {};
    Score points = {};
    std::string moves;

    Game(const Names& names, const Factory& factory, const Matrix& matrix) : matrix(matrix) {
        for (int i = 0; i < 3; ++i) {
            players[i] = factory.create(names[i]);
        }
    }

    void step() {
        moves.clear();
        for (const std::unique_ptr<Strategy>& player : players) {
            moves += player->move();
        }
        points = matrix.points(moves);
        for (int i = 0; i < 3; ++i) {
            total[i] += points[i];
            players[i]->remember(moves[i], moves[(i+1)%3], moves[(i+2)%3]);
        }
    }
};

inline std::vector<std::array<int, 3>> triples(int count) {
    std::vector<std::array<int, 3>> result;
    for (int i = 0; i < count; ++i) {
        for (int j = i + 1; j < count; ++j) {
            for (int k = j + 1; k < count; ++k) {
                result.push_back({i, j, k});
            }
        }
    }
    return result;
}

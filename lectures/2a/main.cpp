#include "game.hpp"
#include <algorithm>
#include <ctime>
#include <iostream>

int main(int argc, char** argv) {
    std::srand(std::time(nullptr));
    std::vector<std::string> names;
    std::string mode, configs;
    Matrix matrix;
    int steps = 10;
    bool given = false;

    try {
        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg.find("--mode=") == 0) mode = arg.substr(7);
            else if (arg.find("--configs=") == 0) configs = arg.substr(10);
            else if (arg.find("--matrix=") == 0) matrix.load(arg.substr(9));
            else if (arg.find("--steps=") == 0) {
                std::size_t end;
                steps = std::stoi(arg.substr(8), &end);
                if (steps < 1 || end != arg.size() - 8) throw std::invalid_argument("Bad steps");
                given = true;
            } else names.push_back(arg);
        }
        if (mode.empty()) mode = names.size() > 3 ? "tournament" : "detailed";
        if (mode != "fast" && mode != "detailed" && mode != "tournament") {
            throw std::invalid_argument("Modes: detailed, fast, tournament");
        }
        if (names.size() < 3 || (names.size() > 3 && mode != "tournament")) {
            throw std::invalid_argument("Choose three players or more for a tournament");
        }

        Factory factory(configs);
        std::vector<long long> scores(names.size());
        for (const std::array<int, 3>& ids : triples(names.size())) {
            Names players = {names[ids[0]], names[ids[1]], names[ids[2]]};
            Game game(players, factory, matrix);
            for (long long step = 0; step < steps || (mode == "detailed" && !given); ++step) {
                if (mode == "detailed") {
                    std::cout << "Enter to play, quit to stop\n";
                    std::string line;
                    if (!std::getline(std::cin, line) || line == "quit") break;
                }
                game.step();
                if (mode == "detailed") {
                    std::cout << "Round " << step + 1 << '\n';
                    for (int i = 0; i < 3; ++i) {
                        std::cout << players[i] << ' ' << game.moves[i] << ' '
                                  << game.points[i] << " total " << game.total[i] << '\n';
                    }
                }
            }
            for (int i = 0; i < 3; ++i) {
                scores[ids[i]] += game.total[i];
                std::cout << players[i] << ' ' << game.total[i] << "  ";
            }
            std::cout << '\n';
        }

        long long best = *std::max_element(scores.begin(), scores.end());
        for (std::size_t i = 0; i < names.size(); ++i) {
            std::cout << names[i] << " total " << scores[i];
            if (scores[i] == best) std::cout << " winner";
            std::cout << '\n';
        }
    } catch (const std::exception& e) {
        std::cerr << e.what() << "\nPlayers: cooperate defect random mirror grudge team\n";
        return 1;
    }
}

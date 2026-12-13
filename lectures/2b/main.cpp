#include "life.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <utility>

Life load(const std::string& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Cannot open " + path);

    int w = 30, h = 12;
    std::string name, rule, line;
    std::vector<std::pair<int, int>> cells;
    int number = 0;
    while (std::getline(file, line)) {
        ++number;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (number == 1) {
            if (line != "#Life 1.06") throw std::runtime_error("Expected #Life 1.06");
        } else if (line.find("#N ") == 0) {
            name = line.substr(3);
        } else if (line.find("#R ") == 0) {
            rule = line.substr(3);
        } else if (line.find("#Size ") == 0) {
            std::istringstream size(line.substr(6));
            if (!(size >> w >> h)) throw std::runtime_error("Invalid #Size");
        } else if (!line.empty() && line[0] != '#') {
            int x, y;
            std::string extra;
            std::istringstream coords(line);
            if (!(coords >> x >> y) || coords >> extra) {
                throw std::runtime_error("Bad coordinates at line " + std::to_string(number));
            }
            cells.emplace_back(x, y);
        }
    }
    if (!number) throw std::runtime_error("Empty file");
    if (name.empty()) {
        std::cerr << "Missing name, using Untitled\n";
        name = "Untitled";
    }
    if (rule.empty()) {
        std::cerr << "Missing rule, using B3/S23\n";
        rule = "B3/S23";
    }
    Life life(w, h, name, Rule(rule));
    for (const std::pair<int, int>& cell : cells) {
        if (life.alive(cell.first, cell.second)) std::cerr << "Repeated cell\n";
        life.add(cell.first, cell.second);
    }
    return life;
}

void dump(const Life& life, const std::string& path) {
    std::ofstream file;
    file.exceptions(std::ios::badbit | std::ios::failbit);
    file.open(path);
    file << "#Life 1.06\n#N " << life.name << "\n#R " << life.rule.text()
         << "\n#Size " << life.width() << ' ' << life.height() << '\n';
    for (int y = 0; y < life.height(); ++y) {
        for (int x = 0; x < life.width(); ++x) {
            if (life.alive(x, y)) file << x << ' ' << y << '\n';
        }
    }
    file.close();
}

void show(const Life& life) {
    std::cout << life.name << ' ' << life.rule.text() << " step " << life.generation << '\n';
    for (int y = 0; y < life.height(); ++y) {
        for (int x = 0; x < life.width(); ++x) {
            std::cout << (life.alive(x, y) ? "O " : ". ");
        }
        std::cout << '\n';
    }
}

int steps(const std::string& text) {
    std::size_t end;
    int n = std::stoi(text, &end);
    if (n < 0 || end != text.size()) throw std::invalid_argument("Invalid iterations");
    return n;
}

void play(Life& life) {
    std::string line;
    const std::string help = "tick [n], t [n], dump <file>, help, exit\n";
    show(life);
    std::cout << help;
    while (std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string cmd, value, extra;
        input >> cmd >> value;
        try {
            if (input >> extra) throw std::invalid_argument("Too many arguments");
            if (cmd == "exit") return;
            if (cmd == "dump" && !value.empty()) {
                dump(life, value);
            } else if (cmd == "tick" || cmd == "t") {
                life.tick(value.empty() ? 1 : steps(value));
                show(life);
            } else {
                std::cout << help;
            }
        } catch (const std::exception& e) {
            std::cerr << e.what() << '\n' << help;
        }
    }
}

int main(int argc, char** argv) {
    try {
        std::string input, output;
        int n = -1;
        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg == "-i" && i + 1 < argc) n = steps(argv[++i]);
            else if (arg == "-o" && i + 1 < argc) output = argv[++i];
            else if (arg.find("--iterations=") == 0) n = steps(arg.substr(13));
            else if (arg.find("--output=") == 0) output = arg.substr(9);
            else if (input.empty() && !arg.empty() && arg[0] != '-') input = arg;
            else throw std::invalid_argument("Bad argument: " + arg);
        }
        Life life(20, 10, "Glider", Rule());
        if (input.empty()) {
            life.add(2, 1);
            life.add(3, 2);
            for (int x = 1; x <= 3; ++x) life.add(x, 3);
        } else {
            life = load(input);
        }
        if (n >= 0 && !output.empty()) {
            life.tick(n);
            dump(life, output);
        } else if (n < 0 && output.empty()) {
            play(life);
        } else {
            throw std::invalid_argument("Set both iterations and output");
        }
    } catch (const std::exception& e) {
        std::cerr << e.what() << "\nlife [input] [-i steps -o output]\n";
        return 1;
    }
}

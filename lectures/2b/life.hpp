#pragma once

#include <algorithm>
#include <stdexcept>
#include <string>
#include <vector>

class Rule {
    std::string birth, survival;

    void check(const std::string& digits) const {
        std::string found;
        for (char c : digits) {
            if (c < '0' || c > '8' || found.find(c) != std::string::npos) {
                throw std::invalid_argument("Invalid rule digits");
            }
            found += c;
        }
    }

public:
    explicit Rule(const std::string& text = "B3/S23") {
        std::size_t pos = text.find("/S");
        if (text.empty() || text[0] != 'B' || pos == std::string::npos) {
            throw std::invalid_argument("Rule must have format B3/S23");
        }
        birth = text.substr(1, pos - 1);
        survival = text.substr(pos + 2);
        check(birth);
        check(survival);
    }

    bool next(bool alive, int neighbors) const {
        const std::string& digits = alive ? survival : birth;
        return digits.find('0' + neighbors) != std::string::npos;
    }

    std::string text() const { return "B" + birth + "/S" + survival; }
};

class Life {
    std::vector<std::string> cells;

    int wrap(int value, int limit) const {
        int result = value % limit;
        return result < 0 ? result + limit : result;
    }

public:
    std::string name;
    Rule rule;
    int generation = 0;

    Life(int w, int h, const std::string& name, const Rule& rule)
        : name(name), rule(rule) {
        if (w < 1 || h < 1 || 1LL * w * h > 10000000) {
            throw std::invalid_argument("Invalid field size");
        }
        cells.assign(h, std::string(w, '.'));
    }

    int width() const { return cells.front().size(); }
    int height() const { return cells.size(); }

    void add(int x, int y) {
        cells[wrap(y, height())][wrap(x, width())] = 'O';
    }

    bool alive(int x, int y) const {
        return cells[wrap(y, height())][wrap(x, width())] == 'O';
    }

    void tick(int count = 1) {
        if (count < 0) throw std::invalid_argument("Negative iteration count");
        std::vector<std::string> next = cells;
        for (int step = 0; step < count; ++step) {
            for (int y = 0; y < height(); ++y) {
                for (int x = 0; x < width(); ++x) {
                    int neighbors = 0;
                    for (int dy = -1; dy <= 1; ++dy) {
                        for (int dx = -1; dx <= 1; ++dx) {
                            if (dx || dy) neighbors += alive(x + dx, y + dy);
                        }
                    }
                    next[y][x] = rule.next(alive(x, y), neighbors) ? 'O' : '.';
                }
            }
            cells.swap(next);
            ++generation;
        }
    }
};

#pragma once
#include <cstdlib>
#include <fstream>
#include <memory>
#include <stdexcept>
#include <string>

class Strategy {
public:
    virtual ~Strategy() = default;
    virtual char move() const = 0;
    virtual void remember(char, char, char) {}
};

class Cooperate : public Strategy {
public:
    char move() const override { return 'C'; }
};

class Defect : public Strategy {
public:
    char move() const override { return 'D'; }
};

class Random : public Strategy {
public:
    char move() const override { return std::rand() % 2 ? 'D' : 'C'; }
};

class Mirror : public Strategy {
    int limit;
    char next = 'C';
public:
    explicit Mirror(int limit) : limit(limit) {}
    char move() const override { return next; }

    void remember(char, char left, char right) override {
        int count = (left == 'D') + (right == 'D');
        next = count >= limit ? 'D' : 'C';
    }
};

class Grudge : public Strategy {
    int patience;
public:
    explicit Grudge(int patience) : patience(patience) {}
    char move() const override { return patience > 0 ? 'C' : 'D'; }

    void remember(char, char left, char right) override {
        if (patience > 0 && (left == 'D' || right == 'D')) {
            --patience;
        }
    }
};

class Team : public Strategy {
    Mirror mirror;
    Grudge grudge;
    char last = 'C';
public:
    explicit Team(int patience) : mirror(1), grudge(patience) {}

    char move() const override {
        if (mirror.move() == grudge.move()) {
            return mirror.move();
        }
        return last;
    }

    void remember(char own, char left, char right) override {
        mirror.remember(own, left, right);
        grudge.remember(own, left, right);
        last = own;
    }
};

class Factory {
    std::string path;

    int parameter(const std::string& name, int value) const {
        if (!path.empty()) {
            std::ifstream file;
            file.exceptions(std::ios::failbit | std::ios::badbit);
            file.open(path + "/" + name + ".txt");
            file >> value;
        }
        if (value < 1 || (name == "mirror" && value > 2)) {
            throw std::invalid_argument("Invalid config for " + name);
        }
        return value;
    }

public:
    explicit Factory(const std::string& path = "") : path(path) {}

    std::unique_ptr<Strategy> create(const std::string& name) const {
        if (name == "cooperate") return std::make_unique<Cooperate>();
        if (name == "defect") return std::make_unique<Defect>();
        if (name == "random") return std::make_unique<Random>();
        if (name == "mirror") return std::make_unique<Mirror>(parameter(name, 1));
        if (name == "grudge") return std::make_unique<Grudge>(parameter(name, 2));
        if (name == "team") return std::make_unique<Team>(parameter(name, 3));
        throw std::invalid_argument("Unknown strategy: " + name);
    }
};

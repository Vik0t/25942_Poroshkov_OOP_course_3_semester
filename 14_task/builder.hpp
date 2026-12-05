#pragma once

#include <string>
#include <vector>

struct House {
    std::string floor;
    std::string walls;
    std::string roof;
    int windows = 0;
    bool terrace = false;
};

struct Documentation {
    std::vector<std::string> pages;
};

class Builder {
public:
    virtual ~Builder() = default;
    virtual void buildFloor(const std::string& material) = 0;
    virtual void buildWalls(const std::string& material) = 0;
    virtual void buildRoof(const std::string& material) = 0;
    virtual void addWindows(int count) = 0;
    virtual void addTerrace() = 0;
};

class HouseBuilder : public Builder {
    House house;

public:
    void buildFloor(const std::string& material) override {
        house.floor = material;
    }

    void buildWalls(const std::string& material) override {
        house.walls = material;
    }

    void buildRoof(const std::string& material) override {
        house.roof = material;
    }

    void addWindows(int count) override {
        house.windows = count;
    }

    void addTerrace() override {
        house.terrace = true;
    }

    House getHouse() const {
        return house;
    }
};

class DocumentationBuilder : public Builder {
    Documentation docs;

public:
    void buildFloor(const std::string& material) override {
        docs.pages.push_back("Floor covering: " + material);
    }

    void buildWalls(const std::string& material) override {
        docs.pages.push_back("Outside walls made of " + material);
    }

    void buildRoof(const std::string& material) override {
        docs.pages.push_back("Roof covering: " + material);
    }

    void addWindows(int count) override {
        docs.pages.push_back("Double glazed windows: " + std::to_string(count));
    }

    void addTerrace() override {
        docs.pages.push_back("Open wooden terrace at the entrance");
    }

    Documentation getDocumentation() const {
        return docs;
    }
};

enum class Model { Summer, Standard, Family };

class Director {
public:
    void build(Builder& builder, Model model) const {
        if (model == Model::Summer) {
            builder.buildFloor("wood");
            builder.buildWalls("timber");
            builder.buildRoof("steel");
            builder.addWindows(2);
        } else {
            builder.buildFloor("laminate");
            builder.buildWalls("insulated panels");
            builder.buildRoof("tiles");
            builder.addWindows(model == Model::Family ? 6 : 4);
        }
        if (model == Model::Family) {
            builder.addTerrace();
        }
    }
};

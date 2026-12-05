#include "builder.hpp"
#include <iostream>

int main() {
    Director director;
    for (Model model : {Model::Summer, Model::Standard, Model::Family}) {
        HouseBuilder builder;
        DocumentationBuilder docs;
        director.build(builder, model);
        director.build(docs, model);

        House house = builder.getHouse();
        Documentation manual = docs.getDocumentation();
        std::cout << house.floor << ", " << house.walls << ", " << house.roof
                  << ", windows: " << house.windows;
        if (house.terrace) {
            std::cout << ", terrace";
        }
        std::cout << '\n';

        int number = 1;
        for (const std::string& page : manual.pages) {
            std::cout << number++ << ". " << page << '\n';
        }
        std::cout << '\n';
    }
}

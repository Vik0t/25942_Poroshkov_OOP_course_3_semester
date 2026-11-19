#include <iostream>
#include <string>

namespace book {

class Author;

class Historian {
public:
    void set_author_birth_year(Author& author, unsigned year) const;
    void set_author_death_year(Author& author, unsigned year) const;
};

class Author {
private:
    std::string name;
    std::string family_name;
    unsigned birth_y;
    unsigned death_y;

    friend void set_name(Author& author, const std::string& name);
    friend void set_family_name(Author& author, const std::string& family_name);
    friend void Historian::set_author_birth_year(Author& author, unsigned year) const;
    friend void Historian::set_author_death_year(Author& author, unsigned year) const;

public:
    Author(const std::string& name, const std::string& family_name,
           unsigned birth_y, unsigned death_y)
        : name(name), family_name(family_name), birth_y(birth_y), death_y(death_y) {}

    void print_author() const {
        std::cout << name << " " << family_name << " " << birth_y << " - " << death_y << '\n';
    }
};

void set_name(Author& author, const std::string& name) {
    author.name = name;
}

void set_family_name(Author& author, const std::string& family_name) {
    author.family_name = family_name;
}

void Historian::set_author_birth_year(Author& author, unsigned year) const {
    author.birth_y = year;
}

void Historian::set_author_death_year(Author& author, unsigned year) const {
    author.death_y = year;
}

}

int main() {
    book::Author author("A.", "Volk", 1890, 1978);
    author.print_author();

    book::set_name(author, "Alexander");
    book::set_family_name(author, "Volkov");
    author.print_author();

    book::Historian historian;
    historian.set_author_birth_year(author, 1891);
    historian.set_author_death_year(author, 1977);
    author.print_author();
}

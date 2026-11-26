#include "../12/human.hpp"
#include <memory>

namespace book {

class Historian : public Human_can_write {
public:
    using Human_can_write::Human_can_write;

    std::string write() const override {
        return name + " writes a history book";
    }
};

class Journalist : public Human_can_write {
public:
    using Human_can_write::Human_can_write;

    std::string write() const override {
        return name + " writes a newspaper article";
    }
};

class Uni {
public:
    virtual ~Uni() = default;
    virtual std::unique_ptr<Human_can_write> factory_method() const = 0;

    std::string alumnus_result() const {
        std::unique_ptr<Human_can_write> graduate = factory_method();
        return graduate->write();
    }
};

class HistorianUni : public Uni {
public:
    std::unique_ptr<Human_can_write> factory_method() const override {
        return std::make_unique<Historian>("Ivan");
    }
};

class JournalistUni : public Uni {
public:
    std::unique_ptr<Human_can_write> factory_method() const override {
        return std::make_unique<Journalist>("Alex");
    }
};

}

void edu_min_act(const book::Uni& uni) {
    std::cout << uni.alumnus_result() << '\n';
}

int main() {
    book::HistorianUni historians;
    book::JournalistUni journalists;
    edu_min_act(historians);
    edu_min_act(journalists);
}

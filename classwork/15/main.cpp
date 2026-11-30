#include <algorithm>
#include <iostream>
#include <memory>
#include <string>
#include <utility>

class Strategy {
public:
    virtual ~Strategy() = default;
    virtual std::string doAlgorithm(std::string data) const = 0;
};

class Ascending : public Strategy {
public:
    std::string doAlgorithm(std::string data) const override {
        std::sort(data.begin(), data.end());
        return data;
    }
};

class Descending : public Strategy {
public:
    std::string doAlgorithm(std::string data) const override {
        std::sort(data.rbegin(), data.rend());
        return data;
    }
};

class Context {
    std::unique_ptr<Strategy> strategy;

public:
    void set_strategy(std::unique_ptr<Strategy> value) {
        strategy = std::move(value);
    }

    void doSomeLogic(const std::string& data) const {
        if (strategy) {
            std::cout << strategy->doAlgorithm(data) << '\n';
        }
    }
};

class Window {
public:
    virtual ~Window() = default;
    virtual std::string show() const = 0;
};

class WindowForText final : public Window {
public:
    std::string show() const override {
        return "Text";
    }
};

class WindowWithBorder : public Window {
    const Window& window;

public:
    explicit WindowWithBorder(const Window& window) : window(window) {}

    std::string show() const override {
        return "[ " + window.show() + " ]";
    }
};

int main() {
    Context context;
    context.set_strategy(std::make_unique<Ascending>());
    context.doSomeLogic("dcabe");
    context.set_strategy(std::make_unique<Descending>());
    context.doSomeLogic("dcabe");

    WindowForText window;
    WindowWithBorder border(window);
    std::cout << window.show() << '\n' << border.show() << '\n';
}

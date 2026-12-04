#include <iostream>
#include <string>
#include <vector>

class Product {
public:
    std::vector<std::string> parts;

    void print() const {
        for (const std::string& part : parts) {
            std::cout << part << ' ';
        }
        std::cout << '\n';
    }
};

class Builder {
public:
    virtual ~Builder() = default;
    virtual void producePartA() = 0;
    virtual void producePartB() = 0;
    virtual void producePartC() = 0;
};

class SpecificBuilder : public Builder {
    Product product;

public:
    void producePartA() override {
        product.parts.push_back("A");
    }

    void producePartB() override {
        product.parts.push_back("B");
    }

    void producePartC() override {
        product.parts.push_back("C");
    }

    Product getProduct() {
        Product result = product;
        product.parts.clear();
        return result;
    }
};

class Director {
public:
    void buildMinimal(Builder& builder) const {
        builder.producePartA();
    }

    void buildFull(Builder& builder) const {
        builder.producePartA();
        builder.producePartB();
        builder.producePartC();
    }
};

int main() {
    SpecificBuilder builder;
    Director director;
    director.buildMinimal(builder);
    builder.getProduct().print();
    director.buildFull(builder);
    builder.getProduct().print();
    builder.producePartB();
    builder.producePartC();
    builder.getProduct().print();
}

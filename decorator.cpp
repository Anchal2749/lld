#include <iostream>
using namespace std;

// Component Interface
class Coffee {
public:
    virtual int getCost() = 0;
    virtual string getDescription() = 0;
    virtual ~Coffee() {}
};

// Concrete Component
class SimpleCoffee : public Coffee {
public:
    int getCost() override {
        return 50;
    }

    string getDescription() override {
        return "Simple Coffee";
    }
};

// Base Decorator
class CoffeeDecorator : public Coffee {
protected:
    Coffee* coffee;

public:
    CoffeeDecorator(Coffee* coffee) {
        this->coffee = coffee;
    }

    virtual ~CoffeeDecorator() {
        delete coffee;
    }
};

// Milk Decorator
class MilkDecorator : public CoffeeDecorator {
public:
    MilkDecorator(Coffee* coffee)
        : CoffeeDecorator(coffee) {}

    int getCost() override {
        return coffee->getCost() + 10;
    }

    string getDescription() override {
        return coffee->getDescription() + " + Milk";
    }
};

// Sugar Decorator
class SugarDecorator : public CoffeeDecorator {
public:
    SugarDecorator(Coffee* coffee)
        : CoffeeDecorator(coffee) {}

    int getCost() override {
        return coffee->getCost() + 5;
    }

    string getDescription() override {
        return coffee->getDescription() + " + Sugar";
    }
};

// Whipped Cream Decorator
class CreamDecorator : public CoffeeDecorator {
public:
    CreamDecorator(Coffee* coffee)
        : CoffeeDecorator(coffee) {}

    int getCost() override {
        return coffee->getCost() + 20;
    }

    string getDescription() override {
        return coffee->getDescription() + " + Whipped Cream";
    }
};

int main() {

    Coffee* coffee = new SimpleCoffee();

    cout << "Base Coffee:\n";
    cout << coffee->getDescription()
         << " | Cost = Rs " << coffee->getCost() << endl;

    cout << "\nAdding Milk...\n";
    coffee = new MilkDecorator(coffee);

    cout << coffee->getDescription()
         << " | Cost = Rs " << coffee->getCost() << endl;

    cout << "\nAdding Sugar...\n";
    coffee = new SugarDecorator(coffee);

    cout << coffee->getDescription()
         << " | Cost = Rs " << coffee->getCost() << endl;

    cout << "\nAdding Whipped Cream...\n";
    coffee = new CreamDecorator(coffee);

    cout << coffee->getDescription()
         << " | Cost = Rs " << coffee->getCost() << endl;

    delete coffee;

    return 0;
}
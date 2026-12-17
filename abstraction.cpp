//Abstraction means hiding implementation details and showing only essential features to the user.
//In C++, abstraction can be achieved using classes and objects. A class can have private members that are not accessible outside the class, and public members that are accessible to the user. 
//This allows us to hide the implementation details of the class and only expose the necessary functionality to the user.
//An abstract class is a class that contains at least one pure virtual function.

/*

#include <iostream>
using namespace std;

class Shape {
public:
    virtual void draw() = 0;   // Pure Virtual Function
};

int main() {
    Shape s;   // Error
}


*/

//In the above example, we have defined an abstract class Shape with a pure virtual function draw(). Since Shape is an abstract class,
// we cannot create an object of it. If we try to create an object of Shape, we will get a compilation error.   


#include <iostream>
using namespace std;

class Shape {
public:
    virtual void draw() = 0;

    virtual ~Shape() {}
};

class Circle : public Shape {
public:
    void draw() override {
        cout << "Drawing Circle" << endl;
    }
};

class Rectangle : public Shape {
public:
    void draw() override {
        cout << "Drawing Rectangle" << endl;
    }
};

int main() {

    Shape* s1 = new Circle();
    Shape* s2 = new Rectangle();

    s1->draw();
    s2->draw();

    delete s1;
    delete s2;

    return 0;
}
#include<iostream>
using namespace std;

//compile time polymorphism is also known as static polymorphism. It is achieved by function overloading and operator overloading. In this type of polymorphism, the function to be called is determined at compile time. The compiler determines which function to call based on the number and type of arguments passed to the function.
//compiler will check the function signature and will call the appropriate function based on the number of arguments passed to it. This is known as function overloading.
class math{
public:
     int add(int a, int b){
         return a+b;
     }
     int add(int a, int b, int c){
        return a+b+c;
     }
    
};


//run time polymorphism
//run time polymorphism is also known as dynamic polymorphism. It is achieved by method overriding. In this type of polymorphism, the function to be called is determined at runtime. The decision of which function to call is made at runtime based on the type of object that is being referred to by the reference variable. This is known as method overriding.
class Animal{
    public:
   virtual void sound(){
        cout<<"Animal produce sound"<<endl;
    }
};

class Dog: public Animal{
    public:
    void sound() override{
        cout<<"Dog Barks"<<endl;
    }
};

class cat:public Animal{
    public:
    void sound() override{
        cout<<"Cat meows"<<endl;
    }
};

int main(){
    math m;
    cout<<m.add(60, 70)<<endl;
    cout<<m.add(100,300,80)<<endl;

    //runtime polymorphism
    Animal* a;
   // a->sound();
    a = new Dog();
    a->sound();
    a = new cat();
    a->sound();
    return 0;
}

//overloading happen in same class but overriding happen in different class(parrent class). Overloading is compile time polymorphism but overriding is run time polymorphism.


#include <iostream>
using namespace std;

class Shape {
public:
    virtual double area() = 0;
    virtual ~Shape() {}
};

class Circle : public Shape {
    double radius;

public:
    Circle(double r) {
        radius = r;
    }

    double area() override {
        return 3.14 * radius * radius;
    }
};

class Rectangle : public Shape {
    double length, width;

public:
    Rectangle(double l, double w) {
        length = l;
        width = w;
    }

    double area() override {
        return length * width;
    }
};

int main() {

    Shape* s1 = new Circle(5);
    Shape* s2 = new Rectangle(4, 6);

    cout << s1->area() << endl;
    cout << s2->area() << endl;

    delete s1;
    delete s2;

    return 0;
}
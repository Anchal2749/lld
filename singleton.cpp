//singleton design
//static methods are used to access the instance of the class the main purpose of singleton design is to ensure that only one instance of the class is created and provide a global point of access to that instance
#include <bits/stdc++.h>
#include <mutex>
using namespace std;



class Singleton {
private:            

    static Singleton* instance; //static pointer to the instance of the class

    // Private constructor to prevent instantiation from outside
    Singleton() {
        cout << "Singleton instance created." << endl;
    }

    public:
    // Static method to get the instance of the class
    static Singleton* getInstance() {
        if (instance == nullptr) {
            instance = new Singleton();
        }
        return instance;
    }
};


/*
class Singleton {
private:            

    static Singleton* instance; //static pointer to the instance of the class
    static mutex mtx;

    // Private constructor to prevent instantiation from outside
    Singleton() {
        cout << "Singleton instance created." << endl;
    }

    public:
    // Static method to get the instance of the class
    static Singleton* getInstance() {
        lock_guard<mutex> lock(mtx); // Lock the mutex to ensure thread safety
        if (instance == nullptr) {
            instance = new Singleton();
        }
        return instance;
    }

};*/



// Initialize the static member
Singleton* Singleton::instance = nullptr;
//mutex Singleton::mtx;

int main() {
    // Accessing the singleton instance
    Singleton* singleton1 = Singleton::getInstance();
    Singleton* singleton2 = Singleton::getInstance();

    // Both pointers should point to the same instance
    if (singleton1 == singleton2) {
        cout << "Both pointers point to the same instance." << endl;
    } else {
        cout << "Different instances exist!" << endl;
    }

    return 0;
}

//what if multiple threads try to access the singleton instance at the same time? This can lead to multiple instances being created. 
//To make it thread-safe, we can use a mutex to lock the instance creation process. Here's an example of a thread-safe singleton implementation:




/*
Definition

Singleton is a Creational Design Pattern that ensures:

Only one object of a class exists.
Provides a global access point to that object.
Why do we use Singleton?

When only one object should exist in the entire application.

Examples
Database Connection
Logger
Configuration Manager
Cache Manager
Thread Pool
Printer Spooler
Basic Rules

✔ Constructor → Private

✔ Static Instance Variable

✔ Static getInstance() Method

✔ Delete Copy Constructor & Assignment Operator

*/

//Types of Singleton
//1. Eager Initialization - Eger initialization is a simple and straightforward approach to implementing the Singleton pattern. In this approach, the singleton instance is created at the time of class loading, regardless of whether it is actually needed or not. This ensures that the instance is available when required, but it may lead to unnecessary resource consumption if the instance is never used.
//2. Lazy Initialization - Lazy initialization is a technique where the singleton instance is created only when it is actually needed, rather than at the time of class loading. This approach helps to conserve resources and improve performance, especially in cases where the singleton instance may not be required during the entire lifetime of the application. The instance is typically created the first time it is requested, and subsequent requests return the same instance. This approach is particularly useful in scenarios where the singleton instance is resource-intensive or has a
//double-checked locking pattern to ensure thread safety. it is important to note that lazy initialization can introduce some complexity and potential issues
//single locking pattern - The double-checked locking pattern is a technique used in multithreaded programming to reduce the overhead of acquiring a lock by first testing the locking criterion (the "lock hint") without actually acquiring the lock. Only if the check indicates that locking is required does the actual lock acquisition proceed. This pattern is often used in the implementation of the Singleton design pattern to ensure that only one instance of a class is created, even in a multithreaded environment.
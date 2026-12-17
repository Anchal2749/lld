//factory design pattern
#include <bits/stdc++.h>


using namespace std;

class Burger{
    public:
    virtual void prepare() = 0;  //pure virtual function
    virtual ~Burger() {}  //virtual destructor to ensure proper cleanup of derived classes
};

//concrete burger classes that implement the Burger interface
class BasicBurger : public Burger{
    public:
    void prepare() override{
        cout<<"Preparing Basic Burger"<<endl;
    }
};

class StandardBurger : public Burger{
    public:
    void prepare() override{
        cout<<"Preparing Standard Burger"<<endl;
    }
};

class PremiumBurger : public Burger{
    public:
    void prepare() override{
        cout<<"Preparing Premium Burger"<<endl;
    }
};


// a simple factory decides which concrete burger class to instantiate based on the input type.

// a factory class decides which burger to create based on the input type

class BasicWheatBurger : public BasicBurger{
    public:
    void prepare() override{
        cout<<"Preparing Basic Wheat Burger"<<endl;
    }
};

class StandardWheatBurger : public StandardBurger{
    public:
    void prepare() override{
        cout<<"Preparing Standard Wheat Burger"<<endl;
    }
};

class PremiumWheatBurger : public PremiumBurger{
    public:
    void prepare() override{
        cout<<"Preparing Premium Wheat Burger"<<endl;
    }
};

// class BurgerFactory{
//     public:
//     Burger* createBurger(string& type){
//         if(type=="basic"){
//             return new BasicBurger();
//         }else if(type=="standard"){
//             return new StandardBurger();
//         }else if(type=="premium"){
//             return new PremiumBurger();
//         }else{
//             return nullptr;
//         }
//     }
// };

class BurgerFactory{
    public:
    virtual Burger* createBurger(string& type) = 0; //pure virtual function
};

class SinghBurgerFactory : public BurgerFactory{
    public:
    Burger* createBurger(string& type) override{
        if(type=="basic"){
            return new BasicWheatBurger();
        }else if(type=="standard"){
            return new StandardWheatBurger();
        }else if(type=="premium"){
            return new PremiumWheatBurger();
        }else{
            return nullptr;
        }
    }
};

class KingBurgerFactory : public BurgerFactory{
    public:
    Burger* createBurger(string& type) override{
        if(type=="basic"){
            return new BasicBurger();
        }else if(type=="standard"){
            return new StandardBurger();
        }else if(type=="premium"){
            return new PremiumBurger();
        }else{
            return nullptr;
        }
    }
};



int main(){

    
    string type;
    cout<<"Enter the type of burger (basic/standard/premium): ";
    cin>>type;

    BurgerFactory* factory = new SinghBurgerFactory();
    Burger* burger = factory->createBurger(type);
    if(burger){
        burger->prepare();
        delete burger;
    }else{
        cout<<"Invalid burger type"<<endl;
    }

    delete factory;

    return 0;
}
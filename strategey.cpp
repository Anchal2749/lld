#include<bits/stdc++.h>
using namespace std;

class PaymentStrategy{
    public:
    virtual void pay(int amount)=0; // pure virtual function is equal to 0, it is used to make the class abstract
    virtual ~PaymentStrategy()=default;
};

//we create concrete classes that implement the PaymentStrategy interface
class UpiPayment:public PaymentStrategy{
    public:
    void pay(int amount) override{
        cout<<"Paying RS"<<amount<<"using UPI payment method"<<endl;
    }
};

class CardPayment:public PaymentStrategy{
    public:
    void pay(int amount) override{
        cout<<"Paying RS"<<amount<<"using Card payment method"<<endl;
    }
};

class PaypalPayment:public PaymentStrategy{
    public:
    void pay(int amount) override{
        cout<<"Paying RS"<<amount<<"using Paypal payment method"<<endl;
    }
};

class ShoppingCart{
    unique_ptr<PaymentStrategy> strategy;
    public:
    void setPaymentStrategy(unique_ptr<PaymentStrategy> newStrategy){
        strategy=move(newStrategy);// we use move semantics to transfer ownership of the unique_ptr to the strategy member variable
    }


    void checkout(double amount){
        if(strategy){
            strategy->pay(amount);
        }else{
            cout<<"Payment strategy is not selected"<<endl;
        }
    }

};

int main(){
    ShoppingCart cart;
    cart.setPaymentStrategy(make_unique<UpiPayment>());
    cart.checkout(500);

    return 0;

}
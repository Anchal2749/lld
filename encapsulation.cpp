//Encapsulation means binding data (variables) and methods (functions) together into a single unit (class) and restricting direct access to data.
//"Data ko hide karna aur controlled way me access provide karna is called Encapsulation."

#include<iostream>
using namespace std;


/// without encapsulation
class BankAccount{
    public:
    string accountholderName;
    int amount;
};

// with encapsulation

class BankAccountwithENC{
    private:
    double balance;
   
    public:

    BankAccountwithENC(){
        balance = 0.0;
    }

    void deposit(double amount){

        if(amount>0){
            balance+=amount;

        }
    }

    double getBalance(){
        return balance;
    }
};

class Car {
private:
    int speed;

public:
    Car() {
        speed = 0;
    }

    void accelerate(int s) {
        if (s > 0)
            speed += s;
    }

    int getSpeed() {
        return speed;
    }
};

int main(){

    Car yourCar;
    yourCar.accelerate(88);
    cout<<"your car speed is: "<<yourCar.getSpeed()<<endl;
    BankAccount account;
    account.accountholderName = "Anchal";
    account.amount = 50000;

    BankAccountwithENC accountWithEncapsulation;
    accountWithEncapsulation.deposit(1000);
    cout<<"Account Holder Name: "<<account.accountholderName<<endl;
    cout<<"Amount: "<<account.amount<<endl;
    cout<<"Encapsulated Balance: "<<accountWithEncapsulation.getBalance()<<endl;
    return 0;
}

//"Encapsulation is the process of wrapping data and functions together into a single unit (class) and restricting direct access to the data using access specifiers like private, protected, and public."
//Data Hiding = Direct access rokna.
//Encapsulation = Data + Methods ko ek class me bundle karna.

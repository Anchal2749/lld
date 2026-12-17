#include<bits/stdc++.h>
using namespace std;    

//facade design pattern
//The Facade Design Pattern is a structural design pattern that provides a simplified interface to a complex

//subsystem 
class Powersuply{
    public:
    void providePower(){
        cout<<"Power is provided"<<endl;
    }
};

class coolingSystem{
    public:
    void cool(){
        cout<<"Cooling system is working"<<endl;
    }
};

class CPU{
    public:
    void initialize(){
        cout<<"CPU initialization started...."<<endl;
    }
};

class Memory{
    public:
    void selfTest(){
        cout<<"Memory self test passed...."<<endl;
    }
};

class BIOS{
    public:
    void boot(CPU& cpu, Memory& memory){
        cout<<"BIOS booting the system...."<<endl;
        cpu.initialize();
        memory.selfTest();
    }
};

class operatingSystem{
    public:
    void load(){
        cout<<"Operating system is loading...."<<endl;
    }
};

//facade class

class ComputerFacade{
    private:
    Powersuply power;
    coolingSystem cooling;
    CPU cpu;
    Memory memory;
    BIOS bios;
    operatingSystem os;


    public:
    void startComputer(){

        cout<<"Starting the computer...."<<endl;
            power.providePower();
            cooling.cool();
            bios.boot(cpu, memory);
            os.load();

            cout<<"Computer started successfully!"<<endl;
    }

};

int main(){
    ComputerFacade computer;
    computer.startComputer();

}

//principal of list knowledge
/*PS C:\Users\Admin\LLD> g++ decorator.cpp -o test3.exe           
PS C:\Users\Admin\LLD> .\decorator.exe  */
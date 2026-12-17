//Command Design Pattern
//Command Design Pattern is a behavioral design pattern that converts a request into an object.
/*
 Parameterize requests
Queue requests
Log requests
Support Undo/Redo operations
Decouple the sender from the receiver
*/
// c:\Users\Admin\OneDrive\Pictures\Screenshots\Screenshot 2026-06-24 013141.png


#include <bits/stdc++.h>
using namespace std;

//command interface
class Command{
    public:
    virtual void execute() = 0;
    virtual void undo()=0;
     virtual ~Command(){}
};

//receiver class
class Light{
    public:
    void On(){
        cout<<"Light is on"<<endl;
    }
    void Off(){
        cout<<"Light is off"<<endl;
    }
};

class Fan{
    public:
    void On(){
        cout<<"Fan is on"<<endl;
    }
    void Off(){
        cout<<"Fan is Off"<<endl;
    }
};

//concrete commond for Light
class LightCommand: public Command{
    private:
    Light* light;
    public:
    LightCommand(Light* light){
        this->light = light;
    }

    void execute() override{
        light->On();
    }
    void undo() override{
        light->Off();
    }
};

//concrete command for Fan
class Fancommand : public Command{
    private:
    Fan* fan;
    public:
    Fancommand(Fan* fan){
        this->fan = fan;
    }

    void execute()override{
        fan->On();
    }
    void undo()override{
        fan->Off();
    }
};

//invoker class -> Remote control static 2D array it have six buttons 3 row and 2 column
class RemoteController{
    private:
    static const int numButtons = 4;
    Command *commands[numButtons];
    bool buttonPressed[numButtons];

    public:
    RemoteController() {
        for (int i = 0; i < numButtons; ++i) {
            commands[i] = nullptr;
            buttonPressed[i] = false;
        }
    }

    void setCommand(int buttonIndex, Command* command) {
        if (buttonIndex >= 0 && buttonIndex < numButtons) {
            if (commands[buttonIndex] != nullptr) 
                delete commands[buttonIndex]; // Clean up previous command
                commands[buttonIndex] = command; // Set new command
                buttonPressed[buttonIndex] = false; // Reset button state
            
        }
    }

    void pressButton(int buttonIndex) {
        if (buttonIndex >= 0 && buttonIndex < numButtons && commands[buttonIndex] != nullptr) {
           if (!buttonPressed[buttonIndex]) {
                commands[buttonIndex]->execute();
                
            } else {
                commands[buttonIndex]->undo();
                
            }
            buttonPressed[buttonIndex] = !buttonPressed[buttonIndex]; // Toggle button state
        }else {
            cout << "Invalid button index or command not set." << endl;
        }
    }

    ~RemoteController() {
        for (int i = 0; i < numButtons; ++i) {
            delete commands[i]; // Clean up allocated commands
        }
    }
};

int main() {
    Light* light = new Light();
    Fan* fan = new Fan();

    Command* lightCommand = new LightCommand(light);
    Command* fanCommand = new Fancommand(fan);

    RemoteController remote;

    remote.setCommand(0, lightCommand);
    remote.setCommand(1, fanCommand);

    cout << "Pressing button 0 (Light):" << endl;
    remote.pressButton(0); // Turn on the light
    remote.pressButton(0); // Turn off the light

    cout << "\nPressing button 1 (Fan):" << endl;
    remote.pressButton(1); // Turn on the fan
    remote.pressButton(1); // Turn off the fan

    delete light;
    delete fan;

    return 0;
}

// In this example, we have implemented the Command Design Pattern to control a Light and a Fan using a RemoteController.
// The Command interface defines the execute() and undo() methods, which are implemented by the concrete command classes LightCommand and FanCommand. The RemoteController 
//acts as the invoker, allowing users to set commands for buttons and press them to execute or undo actions.


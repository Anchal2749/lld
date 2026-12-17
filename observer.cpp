//Observer Pattern ek Behavioral Design Pattern hai jisme ek object (Subject) apne state changes ki 
//notification multiple dependent objects (Observers) ko automatically bhejta hai

#include<bits/stdc++.h>
using namespace std;

//observer interface
//we can not create object of observer class because it is an abstract class. virtual -> runtime polymorphism and = 0 -> pure virtual function
//every observer class must implement the update method to receive notifications from the subject.
/*
Loose Coupling
✅ Easy to Add New Observers
✅ Follows Open/Closed Principle
✅ One-to-Many Relationship
*/
class observer{ //abstract class of observer
    public:
    virtual void update(string videoTittle) = 0;
    ~observer(){}
};

//subject interface
class subject{
    public:
    virtual void subscribe(observer* observer) = 0;
    virtual void unsubscribe(observer* observer) = 0;
    virtual void notify(string videoTittle) = 0;
    ~subject(){}

}; 

//concrete of subject

class YoutubeChannel : public subject{
    private:
    vector<observer*> subscribers;
    string latestVideo;
    public:
    void subscribe(observer* observer) override{
        subscribers.push_back(observer);
    }
    void unsubscribe(observer* observer)override{
        subscribers.erase(remove(subscribers.begin(),subscribers.end(), observer),subscribers.end());
        
    }

    void notify(string videotitle) override{
        for(observer* obs : subscribers){
            obs->update(videotitle);
        }
    }
    void uploadVideo(string videotitle){
        latestVideo = videotitle;
        cout<<"New video uploaded: "<<videotitle<<endl;
        notify(videotitle);
    }
};

//concrete observer
class Subscriber : public observer{
    private:
    string name;
    public:
    Subscriber(string name){
        this->name = name;
    }
    void update(string videoTittle) override{
        cout<<name<<" received notification: New video uploaded: "<<videoTittle<<endl;
    }
};

int main(){
    YoutubeChannel* channel = new YoutubeChannel();

    Subscriber* subscriber1 = new Subscriber("Anchal");
    Subscriber* subscriber2 = new Subscriber("Rohit");
    Subscriber* subscriber3 = new Subscriber("Priya");

    channel->subscribe(subscriber1);
    channel->subscribe(subscriber2);
    channel->subscribe(subscriber3);

    channel->uploadVideo("Design Patterns in C++");

    channel->unsubscribe(subscriber2);

    channel->uploadVideo("Observer Pattern in C++");

    delete channel;
    delete subscriber1;
    delete subscriber2;
    delete subscriber3;

    return 0;
}
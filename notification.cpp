//functional requirements
//Notification generate karana
//Email,SMS aur Push channelssupport karana
//User preference check karana
//Ek event par multiple notification bhejana
//Notification status track karana
//future mein whatsapp ya slack add karana


//nonfunctional requirements
//Easily extensible
//Loose coupling
//Maintanble code
//failure handling
//high scalability


#include<bits/stdc++.h>
using namespace std;

class user{
    public:
    string userid;
    string email;
    string phone;
    string token;

    user(string userid, string email, string phone, string token){
        this->userid = userid;
        this->email = email;
        this->phone = phone;
        this->token = token;
    }
};

class notification{
    public:
    string tittle;
    string message;
    string category;

    notification(string tittle, string message, string category){
        this->tittle=tittle;
        this->message=message;
        this->category=category;
    }
};

class notificationchannel{
    public:
    virtual bool send(const user& u, const notification& n) = 0;
    virtual ~notificationchannel()=default;
};


class EmailChannel:public notificationchannel{
    public:
    bool send(const user&u, const notification& n)override{
        cout<<"Email sent to"<<u.email<<endl;
        cout<<"Subject:"<<n.tittle<<endl;
        cout<<"Message:"<<n.message<<endl;
        return true;
    }
};


class SMSChannel:public notificationchannel{
    public:
    bool send(const user&u, const notification& n)override{
        cout<<"SMS sent to"<<u.phone<<endl;
        cout<<"Subject:"<<n.tittle<<endl;
        cout<<"Message:"<<n.message<<endl;
        return true;
    }
};

class PushChannel:public notificationchannel{
    public:
    bool send(const user&u, const notification& n)override{
        cout<<"Push notification sent to"<<u.token<<endl;
        cout<<"Subject:"<<n.tittle<<endl;
        cout<<"Message:"<<n.message<<endl;
        return true;
    }
};


class channelfactory{
    public:
    //unique_ptr ka use automatic memory management ke liye hai. Isse manually delete nahi karna padega.
    static unique_ptr<notificationchannel> createchannel(const string& channeltype){
        if(channeltype=="email"){
            return make_unique<EmailChannel>();
        }
         if(channeltype=="sms"){
            return make_unique<SMSChannel>();
        } 
        if(channeltype=="push"){
            return make_unique<PushChannel>();
        }

        throw invalid_argument("Invalid channel type");
    }
};


class userpreference{
    private:
    unordered_map<string,bool>preferences;// yah user id aur uske preference ko store karega. true matlab user ne channel ko enable kiya hai, false matlab disable kiya hai.
    public:
    userpreference(){
        //default preferences
        preferences["email"]=true;
        preferences["sms"]=true;
        preferences["push"]=true;
    }

    bool isenabled(string channeltype){
        if(preferences.find(channeltype)!=preferences.end()){
            return preferences[channeltype];
        }
        return false;
    }
    void setpreference(string channeltype, bool enabeled){
        preferences[channeltype]=enabeled;
    }
};

class NotificationService{
    private:
    userpreference userpref;


    public:

    NotificationService(userpreference userpref):userpref(userpref){}

    void sendnotification(const user& u, const notification& n, const vector<string>& channeltypes){

         for(const string& channelType : channeltypes) {

            // Check user preference
            if (!userpref.isenabled(channelType)) {

                cout << channelType
                     << " disabled for user"
                     << endl;

                continue;
            }
             auto channel =
                channelfactory::createchannel(channelType);
            // Send notification
            bool success =
                channel->send(u, n);

            if (success) {
                cout << "Notification successful!"
                     << endl;
            } else {
                cout << "Notification failed!"
                     << endl;
            }

            cout << "--------------------"
                 << endl;
        }
    }
};

int main(){
     user user1(
        "U101",
        "anchal@gmail.com",
        "9876543210",
        "device_123"
    );

    notification notification1(
        "Order Confirmed",
        "Your order has been placed successfully",
        "ORDER"
    );

    userpreference pref;

    pref.setpreference("email", true);
    pref.setpreference("sms", false);
    pref.setpreference("push", false);

    NotificationService service(pref);

    vector<string> channels = {
        "email",
        "sms",
        "push"
    };

    service.sendnotification(
        user1,
        notification1,
        channels
    );

    return 0;

}
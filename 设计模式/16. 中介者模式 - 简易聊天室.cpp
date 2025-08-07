#include <iostream>
#include <string>
#include <vector>
#include <map>


class ChatRoom;

// 抽象用户类
class User{
protected:
    // 所有用户都需要知道中介者
    ChatRoom* chatRoom;

public:
    User(ChatRoom* chatRoom): chatRoom(chatRoom){}
    virtual void send(std::string) = 0;
    virtual void receive(std::string) = 0;
};


// 中介者类
class ChatRoom{
private:
    // 中介者类需要知道所有用户
    std::vector<User*> users;
    std::map<std::string, User*> mp;

public:
    ~ChatRoom(){
        for(User* user: users){
            delete user;
        }
    }

    void addUser(std::string name, User* user){
        users.push_back(user);
        mp[name] = user;
    }

    // 传入一个用户名，查看该用户是否在聊天室中
    User* findUser(std::string name){
        auto it = mp.find(name);
        if(it != mp.end()){
            return it->second;
        }else{
            return nullptr;
        }  
    }

    // 向所有用户通信
    void send(User* sender, std::string message){
        for(User* user: users){
            if(user == sender){
                continue;
            }
            user->receive(message);
        }
    }
};


// 具体用户类
class ConcreteUser: public User{
private:
    std::string name;

public:
    ConcreteUser(std::string name, ChatRoom* chatRoom): name(name), User(chatRoom){}

    void send(std::string message) override {
        chatRoom->send(this, message);
    }

    void receive(std::string message) override {
        std::cout << name << " received: " << message << std::endl;
    }
}; 


int main(){
    ChatRoom chatRoom;

    int n;
    std::cin >> n;
    for(int i = 0; i < n; ++i){
        std::string name;
        std::cin >> name;
        chatRoom.addUser(name, new ConcreteUser(name, &chatRoom));
    }

    std::string name;
    std::string message;
    while(std::cin >> name >> message){
        if(User* sender = chatRoom.findUser(name)){
            sender->send(message);
        }else{
            std::cout << "User no finded!" << std::endl;
        }
    }

    return 0;
}
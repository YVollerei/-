#include <iostream>
#include <vector>
#include <string>
using namespace std;


// 抽象的观察者类
class Observer{
public:
    // 收到通知者的通知后进行更新的方法
    virtual void update(int curTime) = 0;
};

// 抽象主题类，一个接口
class Subject{
public:
    // 添加、删除观察者
    virtual void addObserver(Observer* observer) = 0;
    virtual void removeObserver(Observer* observer) = 0;
    // 通知所有观察者
    virtual void notify() = 0;

    virtual ~Subject() = default;
};

// 具体的主题类
class ConcreteSubject: public Subject{
private:
    int curTime = 0;
    vector<Observer*> observers;
public:
    void addObserver(Observer* observer) override {
        observers.push_back(observer);
    }

    void removeObserver(Observer* observer) override {
        auto it = find(observers.begin(), observers.end(), observer);
        if(it != observers.end()){
            observers.erase(it);
        }
    }

    void notify(){
        for(Observer* observer: observers){
            observer->update(curTime);
        }
    }

    // tick()实现了时间的自增，并调用notify()通知所有观察者
    void tick(){
        curTime = (curTime + 1) % 24;
        notify();
    }
};

// 具体的观察者类
class ConcreteObserver: public Observer{
private:
    string name;
    ConcreteSubject* subject;
public:
    ConcreteObserver(string name, ConcreteSubject* subject): name(name), subject(subject){}

    void update(int curTime) override {
        cout << name << ' ' << curTime << endl;
    }
};


int main(){
    ConcreteSubject xiaominSubject;

    int n;
    cin >> n;
    for(int i = 0; i < n; ++i){
        string name;
        cin >> name;
        xiaominSubject.addObserver(new ConcreteObserver(name, &xiaominSubject));
    }

    int updateTimes;
    cin >> updateTimes;
    for(int i = 0; i < updateTimes; ++i){
        xiaominSubject.tick();
    }

    return 0;
}
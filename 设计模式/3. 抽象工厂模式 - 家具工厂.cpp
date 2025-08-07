#include <iostream>
#include <string>
using namespace std;


// 抽象产品类
class ISofa{
public:
    virtual void produceSofa() = 0;
};

// 具体产品类
class ModernSofa: public ISofa{
public:
    void produceSofa() override {
        cout << "modern sofa" << endl;
    }
};

class ClassicalSofa: public ISofa{
public:
    void produceSofa() override {
        cout << "classical sofa" << endl;
    }
};

// 抽象产品类
class IChair{
public:
    virtual void produceChair() = 0;
};

// 具体产品类
class ModernChair: public IChair{
public:
    void produceChair() override {
        cout << "modern chair" << endl;
    }
};

class ClassicalChair: public IChair{
public:
    void produceChair() override {
        cout << "classical chair" << endl;
    }
};


// 抽象工厂类
class IFactory{
public:
    virtual ISofa* getSofa() = 0;
    virtual IChair* getChair() = 0;
};

// 具体工厂类
class ModernFactory: public IFactory{
public:
    ISofa* getSofa() override {
        return new ModernSofa();
    }

    IChair* getChair() override {
        return new ModernChair();
    }
};

class ClassicalFactory: public IFactory{
public:
    ISofa* getSofa() override {
        return new ClassicalSofa();
    }

    IChair* getChair() override {
        return new ClassicalChair();
    }
};



int main(){
    int n;
    cin >> n;

    for(int i = 0; i < n; ++i){
        IFactory* factory = nullptr;

        // 创建具体工厂实例
        string factoryType;
        cin >> factoryType;
        if(factoryType == "modern"){
            factory = new ModernFactory();
        }else if(factoryType == "classical"){
            factory = new ClassicalFactory();
        }

        // 工厂实例创建对应的一组具体产品类
        IChair* chair = factory->getChair();
        ISofa* sofa = factory->getSofa();
        // 运行产品类的方法
        chair->produceChair();
        sofa->produceSofa();
        
        delete factory;
        delete chair;
        delete sofa;
    }

    return 0;
}
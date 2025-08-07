#include <iostream>
#include <string>
#include <list>


// Receiver类
class DrinkMaker{
public:
    void makeMilkTea(){
        std::cout << "MilkTea is ready!" << std::endl;
    }

    void makeCoffee(){
        std::cout << "Coffee is ready!" << std::endl;
    }

    void makeCola(){
        std::cout << "Cola is ready!" << std::endl;
    }
};


// Command类
class Command{
protected:
    // 包含一个receiver类的引用
    DrinkMaker drinkMaker;

public:
    Command(const DrinkMaker& drinkMaker): drinkMaker(drinkMaker){}

    // 执行命令的方法
    virtual void excuteCommand() = 0;
};

// ConcreteCommand类
class MikeTeaOrder: public Command{
public:
    MikeTeaOrder(const DrinkMaker& drinkMaker): Command(drinkMaker){}

    void excuteCommand() override {
        drinkMaker.makeMilkTea();
    }
};

class CoffeeOrder: public Command{
public:
    CoffeeOrder(const DrinkMaker& drinkMaker): Command(drinkMaker){}

    void excuteCommand() override {
        drinkMaker.makeCoffee();
    }
};

class ColaOrder: public Command{
public:
    ColaOrder(const DrinkMaker& drinkMaker): Command(drinkMaker){}

    void excuteCommand() override {
        drinkMaker.makeCola();
    }
};


// Invoker类，负责管理命令队列，以及通知所有命令执行
class OrderMachine{
private:
    std::list<Command*> commands;

public:
    // 添加命令
    void addOrder(Command* command){
        commands.push_back(command);
    }

    // 执行所有命令
    void Notify(){
        for(Command* command: commands){
            command->excuteCommand();
        }
    }
};


int main(){
    DrinkMaker drinkMaker;
    // 先创建所有的命令实例，也可以等到实际使用时再实例化
    Command* mikeTeaOrder = new MikeTeaOrder(drinkMaker);
    Command* coffeeOrder = new CoffeeOrder(drinkMaker);
    Command* colaOrder = new ColaOrder(drinkMaker);
    OrderMachine orderMachine;

    int n;
    std::cin >> n;
    for(int i = 0; i < n; ++i){
        std::string order;
        std::cin >> order;
        if(order == "MilkTea"){
            orderMachine.addOrder(mikeTeaOrder);
        }else if(order == "Coffee"){
            orderMachine.addOrder(coffeeOrder);
        }else if(order == "Cola"){
            orderMachine.addOrder(colaOrder);
        }
    }

    // 一次性执行所有命令
    orderMachine.Notify();

    delete mikeTeaOrder;
    delete coffeeOrder;
    delete colaOrder;

    return 0;
}
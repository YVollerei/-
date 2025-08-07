#include <iostream>
#include <string>
#include <map>

// 享元模式必须理解外部状态和内部状态
// 内部状态：由享元对象共享，通常是一些不变的状态
// 外部状态：由客户端管理，传入享元对象，通常是一些变化的状态
// “完整”的实例 = 共享的内部状态 + 传入的外部状态



// 外部状态——图形的坐标
class Position{
private:
    int x;
    int y;

public:
    Position(int x, int y): x(x), y(y){}

    int getX() const {
        return x;
    }
    int getY() const {
        return y;
    }
};


// 1.定义享元接口，接受外部状态作为参数并进行处理。
class Shape{
public:
    virtual void drawShape(const Position&) = 0;
};

// 2.实现具体享元类, 存储内部状态。
class ConcreteShape: public Shape{
private:
    // 内部状态：名字、是否是第一次绘制    
    std::string name;
    bool isFirstDraw = true;

public:
    ConcreteShape(std::string name): name(name){}

    void drawShape(const Position& position) override {
        if(isFirstDraw){
            // 第一次绘制输出“draw at”
            std::cout << name << " drawn at (" << position.getX() << ", " << position.getY() << ")" << std::endl;
            isFirstDraw = false;
        }else{
            std::cout << name << " shared at (" << position.getX() << ", " << position.getY() << ")" << std::endl;
        }
    }
};


// 3.创建享元工厂类，创建并管理Flyweight对象，当用户请求一个Flyweight时，享元工厂会提供一个已经创建的实例或者创建一个
class ShapeFactory{
private:
    // 使用map管理享元对象
    std::map<std::string, Shape*> shapes;

public:
    ~ShapeFactory(){
        for(const auto& item: shapes){
            delete item.second;
        }
    }

    Shape* getShape(std::string name){
        // 如果已经有请求的实例就返回该实例，否则创建一个新的返回
        if(shapes.find(name) == shapes.end()){
            shapes[name] = new ConcreteShape(name);
        }
        return shapes[name];
    }
};


// 4.客户端使用享元模式
int main(){
    ShapeFactory factory;

    std::string name;
    int x;
    int y;
    while(std::cin >> name >> x >> y){
        Shape* shape = factory.getShape(name);
        // 传入外部状态
        shape->drawShape(Position(x, y));
    }

    return 0;
}
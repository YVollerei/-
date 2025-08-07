#include <iostream>
#include <list>
#include <string>


/* 访问者模式重点理解双分派技术 */


// 定义抽象访问者（Visitor），声明那些元素可以访问
class Calculator{
public:
    virtual void calculate(class Circle*) = 0;
    virtual void calculate(class Rectangle*) = 0;
};


// 定义元素接口，声明接收访问者的方法accept
class Shape{
public:
    virtual void accept(Calculator*) = 0;
};

// 实现具体元素，实现接受访问者的方法
class Circle: public Shape{
private:
    int r;

public:
    Circle(int r): r(r){} 

    // 双分派
    void accept(Calculator* calculator) override {
        calculator->calculate(this);
    }

    int getR(){
        return r;
    }
};

class Rectangle: public Shape{
private:
    int width;
    int height;

public:
    Rectangle(int width, int height): width(width), height(height){}

    void accept(Calculator* calculator) override {
        calculator->calculate(this);
    }

    int getWidth(){
        return width;
    }

    int getHeight(){
        return height;
    }
};


// 实现具体访问者，实现具体的访问逻辑
class AreaCalculator: public Calculator{
public:
    void calculate(Circle* circle) override {
        double area = 3.14 * circle->getR() * circle->getR();
        std::cout << area << std::endl;
    }

    void calculate(Rectangle* rectangle) override {
        int area = rectangle->getWidth() * rectangle->getHeight();
        std::cout << area << std::endl;
    }
};


// 创建对象结构（ObjectStructure类），提供一个接口让访问者访问它的元素
class ObjectStructure{
private:
    std::list<Shape*> shapes;

public:
    ~ObjectStructure(){
        for(Shape* shape: shapes){
            delete shape;
        }
    }

    void addShape(Shape* shape){
        shapes.push_back(shape);
    }

    void calculateAll(Calculator* calculator){
        for(Shape* shape: shapes){
            shape->accept(calculator);
        }
    }
};



int main(){
    // 创建管理所有元素的对象结构
    ObjectStructure shapes;

    // 向对象结构中添加元素
    int n;
    std::cin >> n;
    for(int i = 0; i < n; ++i){
        std::string shapeType;
        std::cin >> shapeType;
        if(shapeType == "Circle"){
            int r;
            std::cin >> r;
            shapes.addShape(new Circle(r));
        }else if(shapeType == "Rectangle"){
            int width, height;
            std::cin >> width >> height;
            shapes.addShape(new Rectangle(width, height));
        }
    }

    // 创建访问者
    Calculator* areaCalculator = new AreaCalculator();
    // 将访问者传给所有元素
    shapes.calculateAll(areaCalculator);

    delete areaCalculator;

    return 0;
}
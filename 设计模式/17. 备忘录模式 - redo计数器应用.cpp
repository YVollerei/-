#include <iostream>
#include <string>
#include <stack>
using namespace std;


class Memento{
private:
    int val;

public:
    Memento(int val): val(val){}

    int getVal() const {
        return val;
    }
};

class Originator{
private:
    int val = 0;

public:
    Memento* createMemento(){
        return new Memento(val);
    }
    
    void increment(){
        ++val;
    }
    void decrement(){
        --val;
    }

    // 接收一个Memento，从中恢复状态。接收的备忘录可以是undo，也可以是redo
    void setMemento(Memento* memento){
        if(memento){
            val = memento->getVal();
        }else{
            cout << "Empty Memento!" << endl;
        }
    }

    void show(){
        cout << val << endl;
    }
};


class Caretaker{
private:
    // Caretaker负责管理两个备忘录
    // undo备忘录负责记录正常操作
    // redo备忘录负责记录undo操作
    stack<Memento*> undoStack;
    stack<Memento*> redoStack;

public:
    ~Caretaker(){
        // 清空两个备忘录中的元素
        clearStack(undoStack);
        clearStack(redoStack);
    }

    void addMemento(Memento* memento){
        undoStack.push(memento);
        // 进行非undo操作时，清空redo备忘录
        clearStack(redoStack);
    }

    Memento* undo(){
        if(!undoStack.empty()){
            Memento* memento = undoStack.top();
            undoStack.pop();
            // redo备忘录负责记录undo操作
            // 问题：redo应该记录undo前的数值
            redoStack.push(memento);
            return memento;
        }
        return nullptr;
    }

    Memento* redo(){
        if(!redoStack.empty()){
            Memento* memento = redoStack.top();
            redoStack.pop();
            // redo操作也需要被undo备忘录记录
            undoStack.push(memento);
            return memento;
        }
        return nullptr;
    }

private:
    // 清空一个栈的方法
    void clearStack(stack<Memento*> st){
        while(!st.empty()){
            delete st.top();
            st.pop();
        }
    }
};



int main(){
    Originator originator;
    Caretaker caretaker;

    string opr;
    while(cin >> opr){
        if(opr == "Increment"){
            caretaker.addMemento(originator.createMemento());
            originator.increment();    
        }else if(opr == "Decrement"){
            caretaker.addMemento(originator.createMemento());
            originator.decrement();         
        }else if(opr == "Undo"){
            originator.setMemento(caretaker.undo());
        }else if(opr == "Redo"){
            originator.setMemento(caretaker.redo());
        }else{
            cout << "Invalid input!" << endl;
            continue;
        }
        originator.show();
    }

    return 0;
}
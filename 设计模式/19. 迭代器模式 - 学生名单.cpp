#include <iostream>
#include <string>
#include <vector>


class Student{
public:
    std::string name;
    std::string no;

public:
    Student(std::string name, std::string no): name(name), no(no){}
};

// 定义迭代器接口：通常会有检查是否还有下一个元素以及获取下一个元素的方法
class Iterator{
public:
    virtual Student* first() = 0;
    virtual Student* next() = 0;
    virtual bool isDone() = 0;
    virtual Student* currentItem() = 0;
};

// 定义聚合接口：通常包括createIterator()方法，用于创建迭代器
class Aggregate{
public:
    // virtual Iterator* createIterator() = 0;
    virtual ~Aggregate(){};
};


// 具体聚集类需要提供：索引器、当前聚集的size（count）
class StudentList: public Aggregate{
private:
    std::vector<Student*> students;
public:
    int count;

public:
    StudentList():students({}), count(0){}
    ~StudentList(){
        for(Student* student: students){
            delete student;
        }
    }

    Student* getItem(int n){
        return students[n];
    }

    void addStudent(std::string name, std::string no){
        students.push_back(new Student(name, no));
        ++count;
    }
};

// 定义具体迭代器：实现迭代器接口，遍历集合。
class ConcreteIterator: public Iterator{
private:
    StudentList* studentList;
    int current;

public:
    ConcreteIterator(StudentList* studentList): studentList(studentList), current(0){};
    ~ConcreteIterator(){
        delete studentList;
    }

    Student* first() override {
        return studentList->getItem(0);
    }

    Student* next() override {
        if(++current >= studentList->count){
            return nullptr;
        }else{
            return studentList->getItem(current);
        }
    }

    bool isDone() override {
        return (current >= studentList->count) ? true : false;
    }

    Student* currentItem() override {
        return studentList->getItem(current);
    }
};



int main(){
    StudentList* studentList = new StudentList();

    int n;
    std::cin >> n;

    for(int i = 0; i < n; ++i){
        std::string name;
        std::string no;
        std::cin >> name >> no;
        studentList->addStudent(name, no);
    }
    ConcreteIterator* iterator = new ConcreteIterator(studentList);

    for(Student* student = iterator->first(); !iterator->isDone(); student = iterator->next()){
        std::cout << student->name << " " << student->no << std::endl;
    }

    delete iterator;

    return 0;
}
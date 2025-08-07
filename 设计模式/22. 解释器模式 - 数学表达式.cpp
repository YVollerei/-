#include <iostream>
#include <vector>
#include <stack>
#include <string>
#include <sstream>
#include <regex>


// 1.创建抽象表达式接口： 定义解释器的接口，声明一个 interpret 方法，用于解释语言中的表达式。
class Expression{
public:
    virtual int interpret() = 0;
    virtual ~Expression() = default;
};

// 2.创建具体的表达式类：实现抽象表达式接口，用于表示语言中的具体表达式。
// 终结符表达式 - 数字表达式类
class NumberExpression: public Expression{
private:
    int value;

public:
    NumberExpression(int value): value(value){}

    int interpret() override {
        return value;
    }
}; 

// 终结符表达式 - 符号表达式类
class OperatorExpression: public Expression{
private:
    std::string opr;

public:
    OperatorExpression(std::string opr): opr(opr){}

    int interpret() override {
        // 编码：+返回0; *返回1; 其他符号不支持，返回-1
        if(opr == "+"){
            return 0;
        }else if(opr == "*"){
            return 1;
        }
        std::cout << "Invalid operator!" << std::endl;
        return -1;
    }
};

// 3.非终结符表达式：抽象表达式的一种，用于表示语言中的非终结符表达式，通常包含其他表达式。
// 非终结符表达式 - 加法操作
class AddExpression: public Expression{
private:
    Expression* right;
    Expression* left;

public:
    AddExpression(Expression* right, Expression* left): right(right), left(left){}

    ~AddExpression(){
        delete right;
        delete left;
    }

    int interpret() override {
        return right->interpret() + left->interpret();
    }
};

// 非终结符表达式 - 乘法操作
class MultiplyExpression: public Expression{
private:
    Expression* right;
    Expression* left;

public:
    MultiplyExpression(Expression* right, Expression* left): right(right), left(left){}

    ~MultiplyExpression(){
        delete right;
        delete left;
    }

    int interpret() override {
        return right->interpret() * left->interpret();
    }
};


// 解析表达式字符串的函数
// 上下文类（包含解释器需要的一些全局信息或状态）被融入该函数中
int parseExpression(const std::string& expressionString){
    std::istringstream iss(expressionString);

    // 分割字符串，将各个表达式的字符串形式存入vector
    std::vector<std::string> expressionWords;
    std::string expressionWord;
    while(iss >> expressionWord){
        expressionWords.push_back(expressionWord);
    }

    // 创建终结符表达式对象，存入栈
    std::stack<Expression*> st;
    for(std::string expressionWord: expressionWords){
        if(std::regex_match(expressionWord, std::regex("\\d+"))){
            // 使用正则表达式来识别数字
            st.push(new NumberExpression(std::stoi(expressionWord)));
        }else if(expressionWord == "+" || expressionWord == "*"){
            st.push(new OperatorExpression(expressionWord));
        }
    }

    // 逐个从栈中取出元素进行解析
    while(st.size() > 1){
        // 将两个运算对象和运算符取出
        Expression* right = st.top();
        st.pop();
        Expression* opr = st.top();
        st.pop();
        Expression* left = st.top();
        st.pop();

        // 根据运算符创建不同非终结符表达式对象，并将其入栈
        if(opr->interpret() == 0){
            st.push(new AddExpression(right, left));
        }else if(opr->interpret() == 1){
            st.push(new MultiplyExpression(right, left));
        }else if(opr->interpret() == -1){
            return -1;
        }
        delete opr;
    }

    int result = st.top()->interpret();
    delete st.top();
    return result;
}


// 客户端：构建并组合表达式，然后解释表达式。
int main(){
    std::vector<std::string> input_lines;
    std::string line;

    while(std::getline(std::cin, line) && !line.empty()){
        input_lines.push_back(line);
    }

    for(std::string expressionString: input_lines){
        int result = parseExpression(expressionString);
        std::cout << result << std::endl;
    }

    return 0;
}
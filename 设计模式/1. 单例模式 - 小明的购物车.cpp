#include <iostream>
#include <string>
#include <vector>


class Product{
private:
    std::string name;
    int num;

public:
    Product(std::string name, int num): name(name), num(num){}

    std::string getName() const {
        return name;
    }

    int getNum() const {
        return num;
    }
};


class ShoppingCartManager{
private:
    std::vector<Product> products;

private:
    // 私有的构造方法
    ShoppingCartManager(){}

public:
    // 公有的静态方法，用于获取类的实例
    static ShoppingCartManager& getInstance(){
        // 不需要类的静态成员变量来存储实例
        // C++11 保证了静态局部变量在首次初始化时的线程安全性，因此不需要额外的锁或同步机制
        static ShoppingCartManager shoppingCart;
        return shoppingCart;
    }

    void addProduct(const Product& product){
        products.push_back(product);
    }

    void showCart(){
        for(const Product& product: products){
            std::cout << product.getName() << " " << product.getNum() << std::endl;
        }
    }
};


int main(){
    ShoppingCartManager shoppingCart = ShoppingCartManager::getInstance();

    std::string name;
    int num;
    while(std::cin >> name >> num){
        shoppingCart.addProduct(Product(name, num));
    }

    shoppingCart.showCart();

    return 0;
}
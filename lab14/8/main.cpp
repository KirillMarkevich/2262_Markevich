#include <iostream>
#include <vector>

template <typename T>
class numerator {
public:
    static int count;

private:
    int id;
    T value;

public:
    numerator(T val) {
        id = count;
        count++;
        value = val;
    }

    int getid() const {
        return id;
    }

    T getval() const {
        return value;
    }
};

template <typename T>
int numerator<T>::count = 0;

int main() {
    numerator<int> x = 10;
    numerator<int> y = 20;
    numerator<int> z = 30;

    std::cout << "int:" << std::endl;
    std::cout << "x " << x.getid() << " " << x.getval() << std::endl;
    std::cout << "y " << y.getid() << " " << y.getval() << std::endl;
    std::cout << "z " << z.getid() << " " << z.getval() << std::endl;
    std::cout << std::endl;

    numerator<double> a = 1.5;
    numerator<double> b = 2.5;

    std::cout << "double:" << std::endl;
    std::cout << "a " << a.getid() << " " << a.getval() << std::endl;
    std::cout << "b " << b.getid() << " " << b.getval() << std::endl;
    std::cout << std::endl;

    std::vector<numerator<int>> v = {5, 4, 3, 2, 1};

    std::cout << "vector<numerator<int>>" << std::endl;

    for (const auto& obj : v) {
        std::cout << obj.getid() << " " << obj.getval() << std::endl;
    }

    return 0;
}

#include <iostream>
#include <vector>

void dosome_1(const std::vector<int> &V){
    int s = 0;
    for (auto x : V){
        s += x;
    }
    std::cout << &V << " " << s << std::endl;
}

void dosome_2(std::vector<int> &V){
    int s = 0;
    for (auto &x : V){
        s += x;
    }
    std::cout << &V << " " << s << std::endl;
}

void dosome_3(const std::vector<int> V){
    int s = 0;
    for (auto x : V){
        s += x;
    }
    std::cout << &V << " " << s << std::endl;
}

void dosome_4(std::vector<int> V){
    int s = 0;
    for (auto &x : V){
        s += x;
    }
    std::cout << &V << " " << s << std::endl;
}

int main(){
    std::vector<int> V = {1, 2, 3, 4, 5};
    std::cout << &V << std::endl;
    dosome_1(V);
    dosome_2(V);
    std::cout << V[0] << V[1] << V[2] << V[3] << V[4] << std::endl;
    dosome_3(V);
    dosome_4(V);
    return 0;
}

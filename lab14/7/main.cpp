#include <iostream>

template <int N, typename T>
constexpr inline T ipow(T x) {
    if constexpr (N == 1)
        return x;
    else if constexpr (N % 2 == 0)
        return ipow<N / 2>(x * x);
    else
        return ipow<N / 2>(x * x) * x;
}

template <typename T>
constexpr inline T ipow(int N, T x) {
    if (N == 1)
        return x;
    else if (N % 2 == 0)
        return ipow(N / 2, x * x);
    else
        return ipow(N / 2, x * x) * x;
}

int main() {
    int a = 2;
    double b = 2.5;

    std::cout << "2^5 = " << ipow<5>(a) << std::endl;
    std::cout << "2.5^4 = " << ipow<4>(b) << std::endl;

    std::cout << "2^5 = " << ipow(5, a) << std::endl;
    std::cout << "2.5^4 = " << ipow(4, b) << std::endl;

    return 0;
}

#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <tuple>
#include <vector>

using Car = std::tuple<std::string, int, long long, long long>;

static void skip_line(std::istream &in) {
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    std::ifstream in("input.txt");
    std::ofstream out("output.txt");

    int n = 0;
    in >> n;
    skip_line(in);

    std::vector<Car> cars;
    for (int i = 0; i < n; i++) {
        std::string mark;
        int year;
        long long mileage, price;
        std::getline(in, mark);
        if (!mark.empty() && mark.back() == '\r') {
            mark.pop_back();
        }
        in >> year >> mileage >> price;
        skip_line(in);
        if (!in) {
            break;
        }
        cars.emplace_back(mark, year, mileage, price);
    }

    std::stable_sort(cars.begin(), cars.end(), [](const Car &a, const Car &b) {
        return std::get<3>(a) < std::get<3>(b);
    });

    for (const auto &[mark, year, mileage, price] : cars) {
        out << mark << "\n" << year << " " << mileage << " " << price << "\n";
    }
    return 0;
}

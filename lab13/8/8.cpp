#include <iostream>
#include <vector>
#include "package.cpp"

int main(){
    std::vector<box*> objects = {
        new box(10, 8, 5),
        new extbox(10, 8, 5, 1),
        new package(10, 8, 5, 1, 2000, 2),
        new box(4, 3, 2),
        new package(12, 9, 6, 1, 3500, 1),
        new extbox(8, 6, 4, 1),
        new box(7, 5, 3)
    };

    int box_count = 0;
    int extbox_count = 0;
    int package_count = 0;

    for (box* item : objects) {
        if (dynamic_cast<package*>(item) != nullptr) {
            ++package_count;
        }
        else if (dynamic_cast<extbox*>(item) != nullptr) {
            ++extbox_count;
        }
        else {
            ++box_count;
        }
    }

    std::cout << "box objects: " << box_count << std::endl;
    std::cout << "extbox objects: " << extbox_count << std::endl;
    std::cout << "package objects: " << package_count << std::endl;

    for (box* item : objects) {
        delete item;
    }

    return 0;
}

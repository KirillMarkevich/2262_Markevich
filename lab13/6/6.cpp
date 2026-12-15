#include <iostream>
#include <vector>
#include <algorithm>
#include "extbox.cpp"

int main() {
    std::vector<box*> boxes = {
        new box(10, 8, 5),
        new extbox(10, 8, 5, 2),
        new box(4, 3, 2),
        new extbox(8, 6, 4, 1),
        new box(7, 5, 3),
        new extbox(6, 5, 4, 1),
        new box(3, 3, 3),
        new extbox(9, 7, 5, 2)
    };

    std::sort(boxes.begin(), boxes.end(),
        [](const box* a, const box* b) {
            return a->volume() < b->volume();
        });

    for (const box* item : boxes) {
        if (const auto* extended = dynamic_cast<const extbox*>(item)) {
            extended->print();
        }
        else {
            item->print();
        }
        std::cout << "volume = " << item->volume() << std::endl;
    }

    for (box* item : boxes) {
        delete item;
    }

    return 0;
}

#include <iostream>
#include "Goods.h"
#include "Object.h"

#pragma pack(push, 1)
struct GoodsPackedDemo {
    char type;
    double price;
    int qty;
};
#pragma pack(pop)

struct GoodsNoPackDemo {
    char type;
    double price;
    int qty;
};

int main() {
    std::cout << "Size of packed struct: " << sizeof(GoodsPackedDemo) << " bytes\n";
    std::cout << "Size of unpacked struct: " << sizeof(GoodsNoPackDemo) << " bytes\n\n";

    std::cout << "Current object count: " << Object::getCount() << "\n\n";

    try {
        Date d(2026, 13, 1);
    }
    catch (std::invalid_argument e) {
        std::cout << "Caught exception by value: " << e.what() << "\n\n";
    }

    try {
        Date d("2026-01-01");
    }
    catch (DateException& e) {
        std::cout << "Caught exception by reference: " << e.what() << "\n\n";
    }

    try {
        Goods g;
        g.setPrice(-50.5);
    }
    catch (GoodsException* e) {
        std::cout << "Caught exception by pointer: " << e->getMessage() << "\n\n";
        delete e;
    }

    std::cout << "Current object count: " << Object::getCount() << "\n\n";

    try {
        Goods item("Controller;2026.04.10;120.0;15;INV12;2026.04.15");
        item++;
        std::cout << "Quantity after postfix ++: " << item.getQuantity() << "\n";
        --item;
        std::cout << "Quantity after prefix --: " << item.getQuantity() << "\n";
        std::cout << "Storage period: " << item.calculateStoragePeriod() << " days\n";
        std::cout << "Total value via string cast: " << (std::string)item << "\n\n";

        std::cout << "Current object count: " << Object::getCount() << "\n\n";
    }
    catch (...) {}

    try {
        Goods* inventory = new Goods[2];
        inventory[0] = Goods("Inverter;2026.04.01;300.0;5;INV02;2026.04.05");
        inventory[1] = Goods("Cable;2026.04.02;15.5;100;INV03;2026.04.06");

        for (int i = 0; i < 2; ++i) {
            inventory[i].Display();
        }
        std::cout << "\n";

        std::cout << "Current object count with array: " << Object::getCount() << "\n\n";
        delete[] inventory;
    }
    catch (...) {}

    try {
        Goods inputItem;
        inputItem.Read();
        std::cout << "\nInput result:\n";
        inputItem.Display();
        std::cout << "\n";
    }
    catch (GoodsException* e) {
        std::cout << "Input Error: " << e->getMessage() << "\n\n";
        delete e;
    }
    catch (std::exception& e) {
        std::cout << "Input Error: " << e.what() << "\n\n";
    }

    std::cout << "Final object count: " << Object::getCount() << "\n";

    return 0;
}
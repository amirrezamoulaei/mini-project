#pragma once

#include <string>
using namespace std;

class MenuItem {
private:
    int id;
    string name;
    double price;
public:
    MenuItem(int i, string n, double p);
    int getID() const;
    string getName() const;
    double getPrice() const;
};


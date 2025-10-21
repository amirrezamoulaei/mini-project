#include "MenuItem.h"

MenuItem::MenuItem(int i, string n, double p) : id(i), name(n), price(p) {}
int MenuItem::getID() const { return id; }
string MenuItem::getName() const { return name; }
double MenuItem::getPrice() const { return price; }

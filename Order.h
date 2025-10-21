#pragma once

#include "MenuItem.h"
#include <vector>
#include <string>
using namespace std;

enum OrderStatus {
    PENDING,
    DELIVERED,
    CANCELED
};

class Order {
public:
    int orderNumber;
    string studentID;
    string firstName;
    string lastName;
    vector<MenuItem> items;
    OrderStatus status;

    double getTotalPrice() const;
};

string statusToString(OrderStatus s);

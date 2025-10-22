#pragma once

#include "Order.h"
#include <string>
#include <vector>
using namespace std;

class OrderList {
private:
    class OrderNode {
    public:
        Order data;
        OrderNode* next;
        OrderNode(const Order& orderData);
    };
    OrderNode* head;

public:
    OrderList();
    ~OrderList();

    Order* findOrder(int orderNum);
    void addOrderToEnd(const Order& order);
    void addNodeToStart(OrderNode* node);
    OrderNode* removeOrder(int orderNum);

    void saveToFile(const string& filename);
    void loadFromFile(const string& filename, const vector<MenuItem>& menu);

    int getHighestOrderNumber() const;
};

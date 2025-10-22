#include "OrderList.h"
#include <fstream>
#include <sstream>
#include <iostream>
using namespace std;

OrderList::OrderNode::OrderNode(const Order& orderData)
    : data(orderData), next(nullptr) {}

OrderList::OrderList() : head(nullptr) {}

OrderList::~OrderList() {
    while (head != nullptr) {
        OrderNode* temp = head;
        head = head->next;
        delete temp;
    }
}
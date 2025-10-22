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

Order* OrderList::findOrder(int orderNum) {
    OrderNode* current = head;
    while (current != nullptr) {
        if (current->data.orderNumber == orderNum)
            return &(current->data);
        current = current->next;
    }
    return nullptr;
}

void OrderList::addOrderToEnd(const Order& order) {
    OrderNode* newNode = new OrderNode(order);
    if (head == nullptr)
        head = newNode;
    else {
        OrderNode* current = head;
        while (current->next != nullptr)
            current = current->next;
        current->next = newNode;
    }
}

void OrderList::addNodeToStart(OrderNode* node) {
    if (node == nullptr) return;
    node->next = head;
    head = node;
}

OrderList::OrderNode* OrderList::removeOrder(int orderNum) {
    OrderNode* current = head;
    OrderNode* prev = nullptr;

    while (current && current->data.orderNumber != orderNum) {
        prev = current;
        current = current->next;
    }
    if (!current) return nullptr;

    if (prev == nullptr)
        head = current->next;
    else
        prev->next = current->next;

    current->next = nullptr;
    return current;
}

void OrderList::saveToFile(const string& filename) {
    ofstream outFile(filename);
    if (!outFile) {
        cerr << "Error: Nemitoan file " << filename << " ra baz kard.\n";
        return;
    }

    OrderNode* current = head;
    while (current != nullptr) {
        outFile << current->data.orderNumber << ";"
                << current->data.studentID << ";"
                << current->data.firstName << ";"
                << current->data.lastName << ";"
                << current->data.status << "\n";

        for (size_t i = 0; i < current->data.items.size(); ++i) {
            outFile << current->data.items[i].getID()
                    << (i == current->data.items.size() - 1 ? "" : ",");
        }
        outFile << "\n";
        current = current->next;
    }
}

void OrderList::loadFromFile(const string& filename, const vector<MenuItem>& menu) {
    ifstream inFile(filename);
    if (!inFile) {
        cout << "Info: File " << filename << " yaft nashod.\n";
        return;
    }

    string line;
    while (getline(inFile, line)) {
        Order order;
        stringstream ss(line);
        string segment;
        int statusInt;

        getline(ss, segment, ';'); order.orderNumber = stoi(segment);
        getline(ss, segment, ';'); order.studentID = segment;
        getline(ss, segment, ';'); order.firstName = segment;
        getline(ss, segment, ';'); order.lastName = segment;
        getline(ss, segment, ';'); statusInt = stoi(segment);
        order.status = static_cast<OrderStatus>(statusInt);

        if (getline(inFile, line)) {
            stringstream itemSS(line);
            string itemIDStr;
            while (getline(itemSS, itemIDStr, ',')) {
                if (!itemIDStr.empty()) {
                    int itemID = stoi(itemIDStr);
                    for (const auto& menuItem : menu) {
                        if (menuItem.getID() == itemID) {
                            order.items.push_back(menuItem);
                            break;
                        }
                    }
                }
            }
        }
        addOrderToEnd(order);
    }
}

int OrderList::getHighestOrderNumber() const {
    int maxNum = 0;
    OrderNode* current = head;
    while (current != nullptr) {
        if (current->data.orderNumber > maxNum)
            maxNum = current->data.orderNumber;
        current = current->next;
    }
    return maxNum;
}

#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include "MenuItem.h"
#include "Order.h"
#include "OrderList.h"
using namespace std;


void initializeMenu(vector<MenuItem>& menu) {
    menu = {
        MenuItem(1, "Chelo Kebab", 150),
        MenuItem(2, "Ghormeh Sabzi", 120),
        MenuItem(3, "Zereshk Polo", 140),
        MenuItem(4, "Soft Drink", 25),
        MenuItem(5, "Salad", 30)
    };
}

MenuItem* findMenuItem(vector<MenuItem>& menu, int id) {
    for (auto& item : menu)
        if (item.getID() == id)
            return &item;
    return nullptr;
}

void clean_cin() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int get_int(const string& prompt) {
    int input;
    while (true) {
        cout << prompt;
        if (cin >> input) {
            clean_cin();
            return input;
        } else {
            cout << "Voroodi na motabar. Lotfan adad vared konid.\n";
            cin.clear();
            clean_cin();
        }
    }
}

void printOrderDetails(const Order& order) {
    cout << "----------------------------------------\n";
    cout << "Shomare Sefaresh: " << order.orderNumber << "\n";
    cout << "Shomare Daneshjoo: " << order.studentID << "\n";
    cout << "Nam: " << order.firstName << " " << order.lastName << "\n";
    cout << "Vaziat: " << statusToString(order.status) << "\n";
    cout << "Aghlam Sefaresh:\n";
    if (order.items.empty())
        cout << "  - (Sefaresh khali ast)\n";
    else
        for (const auto& item : order.items)
            cout << "  - " << item.getName() << " (" << item.getPrice() << ")\n";
    cout << "Jame Kol: " << order.getTotalPrice() << "\n";
    cout << "----------------------------------------\n";
}
void displayMenu(const vector<MenuItem>& menu) {
    cout << "\n--- Menu Restooran ---\n";
    for (const auto& item : menu)
        cout << "  " << item.getID() << ". " << item.getName()
             << " - " << item.getPrice() << "\n";
    cout << "----------------------------------------\n";
}
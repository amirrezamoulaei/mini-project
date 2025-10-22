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


void addNewOrder(OrderList& pendingList, vector<MenuItem>& menu, int& nextOrderNumber) {
    Order newOrder;
    newOrder.orderNumber = nextOrderNumber++;
    newOrder.status = PENDING;

    cout << "Shomare Daneshjoo: ";
    getline(cin, newOrder.studentID);
    cout << "Nam: ";
    getline(cin, newOrder.firstName);
    cout << "Nam Khanevadegi: ";
    getline(cin, newOrder.lastName);

    while (true) {
        displayMenu(menu);
        int itemID = get_int("Shomare ghaza (0 baraye payan): ");
        if (itemID == 0) {
            if (newOrder.items.empty()) {
                cout << "Sefaresh bayad hadeaghal 1 ghaza dashte bashad.\n";
                continue;
            }
            break;
        }

        MenuItem* item = findMenuItem(menu, itemID);
        if (item) {
            newOrder.items.push_back(*item);
            cout << "'" << item->getName() << "' ezafe shod.\n";
        } else {
            cout << "Ghaza yaft nashod.\n";
        }
    }

    pendingList.addOrderToEnd(newOrder);
    cout << "\nSefaresh jadid ba shomare " << newOrder.orderNumber << " sabt shod.\n";
}

void changeOrder(OrderList& pendingList, vector<MenuItem>& menu) {
    int orderNum = get_int("Shomare sefaresh baraye 'Taghir': ");
    Order* orderToChange = pendingList.findOrder(orderNum);
    if (orderToChange == nullptr) {
        cout << "Sefaresh dar hale anjam yaft nashod.\n";
        return;
    }

    while (true) {
        cout << "\n--- Virayesh Sefaresh " << orderToChange->orderNumber << " ---\n";
        printOrderDetails(*orderToChange);
        cout << "1. Ezafe Kardan Ghaza\n";
        cout << "2. Hazf Kardan Ghaza\n";
        cout << "3. Payan Virayesh\n";
        int choice = get_int("Entekhab konid: ");

        if (choice == 1) {
            displayMenu(menu);
            int itemID = get_int("Shomare ghaza baraye ezafe: ");
            MenuItem* item = findMenuItem(menu, itemID);
            if (item) {
                orderToChange->items.push_back(*item);
                cout << "'" << item->getName() << "' ezafe shod.\n";
            } else {
                cout << "Ghaza yaft nashod.\n";
            }
        } else if (choice == 2) {
            if (orderToChange->items.empty()) {
                cout << "Sefaresh khali ast.\n";
            } else if (orderToChange->items.size() == 1) {
                cout << "Nemitoan akharin ghaza ra hazf kard.\n";
            } else {
                cout << "Aghlam Feli:\n";
                for (size_t i = 0; i < orderToChange->items.size(); ++i)
                    cout << "  " << (i + 1) << ". " << orderToChange->items[i].getName() << "\n";
                int itemIndex = get_int("Shomare ghaza baraye hazf (1-" + to_string(orderToChange->items.size()) + "): ");
                if (itemIndex > 0 && itemIndex <= orderToChange->items.size()) {
                    string removedName = orderToChange->items[itemIndex - 1].getName();
                    orderToChange->items.erase(orderToChange->items.begin() + (itemIndex - 1));
                    cout << "'" << removedName << "' hazf shod.\n";
                } else {
                    cout << "Shomare na motabar.\n";
                }
            }
        } else if (choice == 3) {
            cout << "Virayesh payan yaft.\n";
            break;
        } else {
            cout << "Entekhab na motabar.\n";
        }
    }
}

void reviewOrder(OrderList& pending, OrderList& delivered, OrderList& canceled) {
    int orderNum = get_int("Shomare sefaresh baraye 'Barresi': ");
    Order* found = pending.findOrder(orderNum);
    if (found) { printOrderDetails(*found); return; }
    found = delivered.findOrder(orderNum);
    if (found) { printOrderDetails(*found); return; }
    found = canceled.findOrder(orderNum);
    if (found) { printOrderDetails(*found); return; }
    cout << "Sefaresh ba in shomare yaft nashod.\n";
}

int getNextOrderNumber(OrderList& list1, OrderList& list2) {
    int max1 = list1.getHighestOrderNumber();
    int max2 = list2.getHighestOrderNumber();
    return (max1 > max2 ? max1 : max2) + 1;
}
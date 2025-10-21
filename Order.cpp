#include "Order.h"

double Order::getTotalPrice() const {
    double total = 0.0;
    for (const auto& item : items)
        total += item.getPrice();
    return total;
}

string statusToString(OrderStatus s) {
    if (s == PENDING) return "Dar Hale Anjam (Pending)";
    if (s == DELIVERED) return "Tahvil Dade Shod (Delivered)";
    if (s == CANCELED) return "Cancel Shod (Canceled)";
    return "Namaloom (Unknown)";
}
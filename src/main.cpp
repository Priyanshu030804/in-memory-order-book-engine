#include "OrderBook.h"

#include <iostream>
#include <sstream>

using namespace std;

int main() {

    OrderBook book;

    string line;

    while (getline(cin, line)) {

        if (line.empty()) {
            continue;
        }

        stringstream ss(line);

        string firstWord;

        ss >> firstWord;

        // CANCEL command
        if (firstWord == "CANCEL") {

            string orderId;

            ss >> orderId;

            book.cancelOrder(orderId);
        }

        // Regular order
        else {

            Order order;

            order.id = firstWord;

            ss >> order.side
               >> order.price
               >> order.quantity;

            book.processOrder(order);
        }
    }

    book.printBook();

    return 0;
}
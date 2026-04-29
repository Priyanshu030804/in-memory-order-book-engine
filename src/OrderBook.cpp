#include "OrderBook.h"

#include <iostream>
#include <iomanip>

using namespace std;

void OrderBook::processOrder(Order order) {

    order.timestamp = currentTime++;

    // BUY ORDER
    if (order.side == "BUY") {

        while (!asks.empty() &&
               order.quantity > 0 &&
               (order.price == 0 || asks.begin()->first <= order.price)) {

            auto bestAsk = asks.begin();

            auto& queue = bestAsk->second;

            Order& resting = queue.front();

            // Self trade prevention
            if (order.id == resting.id) {
                break;
            }

            int tradeQty = min(order.quantity, resting.quantity);

            cout << fixed << setprecision(2);

            cout << "TRADE "
                 << order.id << " "
                 << resting.id << " "
                 << resting.price << " "
                 << tradeQty << endl;

            order.quantity -= tradeQty;
            resting.quantity -= tradeQty;

            if (resting.quantity == 0) {
                queue.pop_front();
            }

            if (queue.empty()) {
                asks.erase(bestAsk);
            }
        }

        // Rest remaining LIMIT order
        if (order.quantity > 0 && order.price != 0) {
            bids[order.price].push_back(order);
        }
    }

    // SELL ORDER
    else if (order.side == "SELL") {

        while (!bids.empty() &&
               order.quantity > 0 &&
               (order.price == 0 || bids.begin()->first >= order.price)) {

            auto bestBid = bids.begin();

            auto& queue = bestBid->second;

            Order& resting = queue.front();

            // Self trade prevention
            if (order.id == resting.id) {
                break;
            }

            int tradeQty = min(order.quantity, resting.quantity);

            cout << fixed << setprecision(2);

            cout << "TRADE "
                 << resting.id << " "
                 << order.id << " "
                 << resting.price << " "
                 << tradeQty << endl;

            order.quantity -= tradeQty;
            resting.quantity -= tradeQty;

            if (resting.quantity == 0) {
                queue.pop_front();
            }

            if (queue.empty()) {
                bids.erase(bestBid);
            }
        }

        // Rest remaining LIMIT order
        if (order.quantity > 0 && order.price != 0) {
            asks[order.price].push_back(order);
        }
    }
}

void OrderBook::cancelOrder(const string& orderId) {

    // Search in bids
    for (auto bidIt = bids.begin(); bidIt != bids.end(); ++bidIt) {

        auto& queue = bidIt->second;

        for (auto orderIt = queue.begin(); orderIt != queue.end(); ++orderIt) {

            if (orderIt->id == orderId) {

                queue.erase(orderIt);

                if (queue.empty()) {
                    bids.erase(bidIt);
                }

                return;
            }
        }
    }

    // Search in asks
    for (auto askIt = asks.begin(); askIt != asks.end(); ++askIt) {

        auto& queue = askIt->second;

        for (auto orderIt = queue.begin(); orderIt != queue.end(); ++orderIt) {

            if (orderIt->id == orderId) {

                queue.erase(orderIt);

                if (queue.empty()) {
                    asks.erase(askIt);
                }

                return;
            }
        }
    }
}

void OrderBook::printBook() {

    cout << "\n--- Book ---" << endl;

    cout << "ASK:" << endl;

    int count = 0;

    for (auto& level : asks) {

        if (count == 5) break;

        int totalQty = 0;

        for (auto& order : level.second) {
            totalQty += order.quantity;
        }

        cout << fixed << setprecision(2)
             << level.first
             << " x "
             << totalQty
             << endl;

        count++;
    }

    if (asks.empty()) {
        cout << "(empty)" << endl;
    }

    cout << "BID:" << endl;

    count = 0;

    for (auto& level : bids) {

        if (count == 5) break;

        int totalQty = 0;

        for (auto& order : level.second) {
            totalQty += order.quantity;
        }

        cout << fixed << setprecision(2)
             << level.first
             << " x "
             << totalQty
             << endl;

        count++;
    }

    if (bids.empty()) {
        cout << "(empty)" << endl;
    }
}
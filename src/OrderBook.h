#ifndef ORDERBOOK_H
#define ORDERBOOK_H

#include "Order.h"
#include <map>
#include <deque>
#include <unordered_map>
#include <functional>

class OrderBook {
private:
    std::map<double, std::deque<Order>, std::greater<double>> bids;
    std::map<double, std::deque<Order>> asks;

    long long currentTime = 0;

public:
    void processOrder(const Order& order);
    void cancelOrder(const std::string& orderId);
    void printBook();
};

#endif
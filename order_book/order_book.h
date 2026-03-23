#pragma once

#include <map>
#include <deque>
#include <unordered_map>
#include "../common/order.h"
#include "../market_data/market_publisher.h"

class OrderBook
{
private:

    std::map<double, std::deque<Order>> bids;
    std::map<double, std::deque<Order>> asks;

    std::unordered_map<uint64_t, Order*> order_index;

    MarketPublisher publisher;
    double last_best_bid = 0;
    double last_best_ask = 0;

public:

    void add_order(const Order& order);
    void cancel_order(uint64_t order_id);

    void match_orders();
    void print_book();

    double get_best_bid();
    double get_best_ask();
};
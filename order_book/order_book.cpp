#include "order_book.h"
#include <iostream>
#include <algorithm>

void OrderBook::add_order(const Order& order)
{
    if (order.side == Side::BUY)
    {
        bids[order.price].push_back(order);
        order_index[order.order_id] = &bids[order.price].back();
    }
    else
    {
        asks[order.price].push_back(order);
        order_index[order.order_id] = &asks[order.price].back();
    }

    // publish updated top of book ONLY if price changed
    double best_bid = get_best_bid();
    double best_ask = get_best_ask();

    if (best_bid != last_best_bid)
    {
        publisher.publish_best_bid(best_bid, 0);
        last_best_bid = best_bid;
    }

    if (best_ask != last_best_ask)
    {
        publisher.publish_best_ask(best_ask, 0);
        last_best_ask = best_ask;
    }
}

void OrderBook::cancel_order(uint64_t order_id)
{
    auto it = order_index.find(order_id);

    if (it == order_index.end())
    {
        std::cout << "Order not found\n";
        return;
    }

    Order* order = it->second;

    order->quantity = 0;

    order_index.erase(order_id);

    std::cout << "Order " << order_id << " cancelled\n";
}

void OrderBook::print_book()
{
    std::cout << "----- ORDER BOOK -----" << std::endl;

    std::cout << "BIDS:" << std::endl;
    for (auto it = bids.rbegin(); it != bids.rend(); ++it)
    {
        uint32_t total = 0;

        for (const auto& o : it->second)
            total += o.quantity;

        std::cout << it->first << " : " << total << std::endl;
    }

    std::cout << "ASKS:" << std::endl;
    for (auto it = asks.begin(); it != asks.end(); ++it)
    {
        uint32_t total = 0;

        for (const auto& o : it->second)
            total += o.quantity;

        std::cout << it->first << " : " << total << std::endl;
    }
}

void OrderBook::match_orders()
{
    while (!bids.empty() && !asks.empty())
    {
        double best_bid = bids.rbegin()->first;
        double best_ask = asks.begin()->first;

        if (best_bid < best_ask)
            break;

        auto& bid_queue = bids.rbegin()->second;
        auto& ask_queue = asks.begin()->second;

        Order& bid_order = bid_queue.front();
        Order& ask_order = ask_queue.front();

        uint32_t trade_qty = std::min(bid_order.quantity, ask_order.quantity);

        // publish trade
        publisher.publish_trade(best_ask, trade_qty);

        bid_order.quantity -= trade_qty;
        ask_order.quantity -= trade_qty;

        if (bid_order.quantity == 0)
        {
            order_index.erase(bid_order.order_id);
            bid_queue.pop_front();
        }

        if (ask_order.quantity == 0)
        {
            order_index.erase(ask_order.order_id);
            ask_queue.pop_front();
        }

        if (bid_queue.empty())
            bids.erase(best_bid);

        if (ask_queue.empty())
            asks.erase(best_ask);
    }
}

double OrderBook::get_best_bid()
{
    if (bids.empty())
        return 0;

    return bids.rbegin()->first;
}

double OrderBook::get_best_ask()
{
    if (asks.empty())
        return 0;

    return asks.begin()->first;
}
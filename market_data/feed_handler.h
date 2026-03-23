#pragma once

#include "../order_book/order_book.h"
#include "../common/order.h"

class FeedHandler
{
private:
    OrderBook& order_book;

public:
    FeedHandler(OrderBook& ob);

    void process_event(const Order& order);

    void cancel_event(uint64_t order_id);
};
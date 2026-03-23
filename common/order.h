#pragma once

#include <cstdint>

enum class Side
{
    BUY,
    SELL
};

struct Order
{
    uint64_t order_id;
    Side side;
    double price;
    uint32_t quantity;

    // default constructor (needed for queue buffer)
    Order()
        : order_id(0), side(Side::BUY), price(0.0), quantity(0)
    {}

    // normal constructor
    Order(uint64_t id, Side s, double p, uint32_t q)
        : order_id(id), side(s), price(p), quantity(q)
    {}
};
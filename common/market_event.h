#pragma once

#include "order.h"

enum class EventType
{
    ADD,
    CANCEL
};

struct MarketEvent
{
    EventType type;
    Order order;
    uint64_t cancel_id;

    MarketEvent()
        : type(EventType::ADD), order(), cancel_id(0)
    {}

    static MarketEvent Add(const Order& o)
    {
        MarketEvent e;
        e.type = EventType::ADD;
        e.order = o;
        return e;
    }

    static MarketEvent Cancel(uint64_t id)
    {
        MarketEvent e;
        e.type = EventType::CANCEL;
        e.cancel_id = id;
        return e;
    }
};
#pragma once
#include <cstdint>

enum class MessageType
{
    ADD_ORDER,
    CANCEL_ORDER,
    TRADE
};

struct MarketMessage
{
    MessageType type;
    uint64_t order_id;
    double price;
    uint32_t quantity;
};
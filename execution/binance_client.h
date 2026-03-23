#pragma once

#include <string>

class BinanceClient
{
public:
    void place_order(
        const std::string& symbol,
        const std::string& side,
        double quantity,
        double price
    );
};
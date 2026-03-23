#pragma once

#include <iostream>
#include <cstdint>

class MarketPublisher
{
public:

    void publish_best_bid(double price, uint32_t qty)
    {
        std::cout << "BEST_BID " << price << " " << qty << "\n";
    }

    void publish_best_ask(double price, uint32_t qty)
    {
        std::cout << "BEST_ASK " << price << " " << qty << "\n";
    }

    void publish_trade(double price, uint32_t qty)
    {
        std::cout << "TRADE " << price << " " << qty << "\n";
    }
};
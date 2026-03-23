#include "execution_engine.h"
#include "binance_client.h"

#include <iostream>

void ExecutionEngine::send_order(const Order& order)
{
    std::string side =
        (order.side == Side::BUY) ? "BUY" : "SELL";

    // 🔥 Convert internal → real quantity
    double real_qty = order.quantity / 1000.0;

    std::cout << "EXECUTION -> "
              << side
              << " "
              << real_qty
              << " @ "
              << order.price
              << std::endl;

    BinanceClient client;

    client.place_order(
        "BTCUSDT",
        side,
        real_qty,
        order.price
    );
}
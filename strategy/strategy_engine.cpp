#include "strategy_engine.h"
#include "../common/order.h"
#include <iostream>

static uint64_t order_id_counter = 100000;

// 🔥 Track inventory
static int position = 0;
static const int MAX_POSITION = 5;

// 🔥 FIXED constructor
StrategyEngine::StrategyEngine(OrderBook& ob, Dashboard& db)
    : order_book(ob), dashboard(db)
{
}

void StrategyEngine::on_market_update()
{
    double best_bid = order_book.get_best_bid();
    double best_ask = order_book.get_best_ask();

    if (best_bid == 0 && best_ask == 0)
        return;

    double market_price = 68300;
    double spread = 50;

    double buy_price  = market_price - spread;
    double sell_price = market_price + spread;

    double qty = 0.002;
    int internal_qty = static_cast<int>(qty * 1000);

    std::cout << "Strategy triggered | qty: "
              << qty
              << " | position: "
              << position
              << std::endl;

    // 🔥 BUY SIDE
    if (position < MAX_POSITION)
    {
        Order buy_order(
            order_id_counter++,
            Side::BUY,
            buy_price,
            internal_qty
        );

        execution.send_order(buy_order);
        position++;

        std::cout << "Placed BUY @ " << buy_price << std::endl;
    }

    // 🔥 SELL SIDE
    if (position > -MAX_POSITION)
    {
        Order sell_order(
            order_id_counter++,
            Side::SELL,
            sell_price,
            internal_qty
        );

        execution.send_order(sell_order);
        position--;

        std::cout << "Placed SELL @ " << sell_price << std::endl;
    }

    // 🔥 DASHBOARD UPDATE (VERY IMPORTANT)
    dashboard.update_price(market_price);
    dashboard.update_position(position);
    dashboard.update_pnl(position * market_price * 0.001);

    dashboard.render();
}
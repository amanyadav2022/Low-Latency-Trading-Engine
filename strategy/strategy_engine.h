#pragma once

#include "../order_book/order_book.h"
#include "../risk/risk_manager.h"
#include "../execution/execution_engine.h"
#include "../common/dashboard.h"

class StrategyEngine
{
private:
    Dashboard& dashboard;
    OrderBook& order_book;
    RiskManager risk;
    ExecutionEngine execution;

public:

    // 🔥 FIXED constructor
    StrategyEngine(OrderBook& ob, Dashboard& db);

    void on_market_update();
};
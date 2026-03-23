#include "risk_manager.h"

void RiskManager::on_buy(double price, int qty)
{
    position += qty;
    cash -= price * qty;
}

void RiskManager::on_sell(double price, int qty)
{
    position -= qty;
    cash += price * qty;
}

double RiskManager::get_position()
{
    return position;
}

double RiskManager::get_pnl(double market_price)
{
    return cash + position * market_price;
}
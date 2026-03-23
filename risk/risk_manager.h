#pragma once

class RiskManager
{
private:

    double position = 0;
    double cash = 0;

public:

    void on_buy(double price, int qty);

    void on_sell(double price, int qty);

    double get_position();

    double get_pnl(double market_price);
};
#pragma once

#include <iostream>
#include <mutex>

class Dashboard
{
private:
    std::mutex mtx;

    double last_price = 0;
    int position = 0;
    double pnl = 0;

public:

    void update_price(double price)
    {
        std::lock_guard<std::mutex> lock(mtx);
        last_price = price;
    }

    void update_position(int pos)
    {
        std::lock_guard<std::mutex> lock(mtx);
        position = pos;
    }

    void update_pnl(double value)
    {
        std::lock_guard<std::mutex> lock(mtx);
        pnl = value;
    }

    void render()
    {
        std::lock_guard<std::mutex> lock(mtx);

        system("cls"); // clear terminal (Windows)

        std::cout << "=============================\n";
        std::cout << "     HFT LIVE DASHBOARD\n";
        std::cout << "=============================\n\n";

        std::cout << "Price     : " << last_price << "\n";
        std::cout << "Position  : " << position << "\n";
        std::cout << "PnL       : " << pnl << "\n";

        std::cout << "\n=============================\n";
    }
};
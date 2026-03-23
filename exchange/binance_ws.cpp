#include "binance_ws.h"

#include <iostream>
#include <thread>
#include <chrono>

#include <boost/asio.hpp>
#include <boost/beast.hpp>
#include <boost/beast/websocket.hpp>

#include "../common/json.hpp"

using tcp = boost::asio::ip::tcp;
namespace websocket = boost::beast::websocket;
using json = nlohmann::json;

BinanceWS::BinanceWS(const std::string& stream_url,
                     EventQueue<MarketEvent>& q)
    : url(stream_url), running(false), queue(q)
{
}

void BinanceWS::start()
{
    running = true;
    ws_thread = std::thread(&BinanceWS::run, this);
}

void BinanceWS::stop()
{
    running = false;

    if (ws_thread.joinable())
        ws_thread.join();
}

void BinanceWS::run()
{
    std::cout << "Connecting to Binance stream:\n";
    std::cout << url << std::endl;

    while (running)
    {
        // Simulated Binance trade message
        std::string msg =
            R"({"e":"trade","s":"BTCUSDT","p":"70650.12","q":"0.001"})";

        json data = json::parse(msg);

        double price = std::stod(data["p"].get<std::string>());
        double qty   = std::stod(data["q"].get<std::string>());

        std::cout << "Trade Price: "
                  << price
                  << " Qty: "
                  << qty
                  << std::endl;

        queue.push(
            MarketEvent::Add(
                Order(1, Side::BUY, price,
                      static_cast<uint32_t>(qty * 1000))
            )
        );

        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}
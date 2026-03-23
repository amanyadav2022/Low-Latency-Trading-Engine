#pragma once

#include <string>
#include <thread>
#include <atomic>
#include "../common/event_queue.h"
#include "../common/market_event.h"

class BinanceWS
{
private:
    std::string url;
    std::thread ws_thread;
    std::atomic<bool> running;

    EventQueue<MarketEvent>& queue;

public:
    BinanceWS(const std::string& stream_url,
              EventQueue<MarketEvent>& q);

    void start();
    void stop();

private:
    void run();
};
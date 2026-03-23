#include <iostream>
#include <thread>
#include <chrono>

#include "../order_book/order_book.h"
#include "../common/event_queue.h"
#include "../common/market_event.h"
#include "../strategy/strategy_engine.h"
#include "../common/dashboard.h"   // 🔥 ADD THIS

EventQueue<MarketEvent> queue(1000000);

void feed_thread()
{
    std::cout << "Feed thread started\n";

    for (int i = 0; i < 10000; i++)
    {
        queue.push(
            MarketEvent::Add(
                Order(i, Side::BUY, 100 + (i % 10), 10)
            )
        );

        if (i % 1000 == 0)
            std::cout << "Feed pushed: " << i << "\n";

        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }

    std::cout << "Feed thread finished\n";
}

void engine_thread(OrderBook& book, StrategyEngine& strategy)
{
    std::cout << "Engine thread started\n";

    MarketEvent event;
    int processed = 0;

    while (processed < 10000)
    {
        if (queue.pop(event))
        {
            std::cout << "Event received\n";

            if (event.type == EventType::ADD)
                book.add_order(event.order);

            // 🔥 triggers strategy + dashboard
            strategy.on_market_update();

            processed++;
        }
        else
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    }

    std::cout << "Engine thread finished\n";
}

int main()
{
    std::cout << "🚀 HFT System Started...\n";

    OrderBook book;

    // 🔥 CREATE DASHBOARD
    Dashboard dashboard;

    // 🔥 PASS dashboard to strategy
    StrategyEngine strategy(book, dashboard);

    std::thread producer(feed_thread);
    std::thread consumer(engine_thread, std::ref(book), std::ref(strategy));

    producer.join();
    consumer.join();

    std::cout << "✅ HFT System Finished\n";

    return 0;
}
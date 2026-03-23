#include "feed_handler.h"

FeedHandler::FeedHandler(OrderBook& ob)
    : order_book(ob)
{
}

void FeedHandler::process_event(const Order& order)
{
    order_book.add_order(order);
}

void FeedHandler::cancel_event(uint64_t order_id)
{
    order_book.cancel_order(order_id);
}
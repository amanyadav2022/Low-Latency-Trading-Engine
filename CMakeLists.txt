cmake_minimum_required(VERSION 3.10)

project(HFT_Trading_System)

set(CMAKE_CXX_STANDARD 17)

# ✅ Ensure console output works
set(CMAKE_EXE_LINKER_FLAGS "-Wl,-subsystem,console")

include_directories(include)

add_executable(
    hft_system
    src/main.cpp
    order_book/order_book.cpp
    market_data/feed_handler.cpp
    market_data/market_publisher.cpp
    strategy/strategy_engine.cpp
    risk/risk_manager.cpp
    execution/execution_engine.cpp
    execution/binance_client.cpp
)

# 🔥 Link Windows networking libs
target_link_libraries(hft_system
    ws2_32
    winhttp
    bcrypt
)
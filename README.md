# 🚀 Low Latency Trading Engine (C++)

A high-performance, event-driven trading system built from scratch in C++ with real-time order execution and a live terminal dashboard.

This project demonstrates core concepts used in **low-latency systems**, including multithreading, lock-free data structures, and modular system design.

---

## 🔧 Features

* ⚡ **Event-driven architecture**
* 🧵 **Multi-threaded pipeline** (feed → engine → execution)
* 📊 **Custom Order Book implementation**
* 🧠 **Strategy Engine (market-making logic)**
* 🛡 **Risk Management (position control)**
* 🔗 **Execution Engine (Binance API integration)**
* 🔐 **HMAC SHA256 signing for secure API requests**
* 📺 **Live terminal dashboard (price, position, PnL)**

---

## ⚙️ Tech Stack

* **Language:** C++17
* **Networking:** WinHTTP
* **Concurrency:** std::thread, atomic operations
* **Architecture:** Event-driven, modular design
* **Exchange:** Binance Spot Testnet API

---

## 🏗 System Architecture

```
Market Feed → Event Queue → Strategy Engine → Execution Engine → Exchange
                                     ↓
                                 Dashboard
```

---

## 📊 Dashboard Output (Sample)

```
=============================
     HFT LIVE DASHBOARD
=============================

Price     : 68300
Position  : 1
PnL       : 68.3

=============================
```

---

## 🚀 How It Works

1. **Market events** are generated and pushed into a lock-free queue
2. **Strategy engine** processes events and generates buy/sell signals
3. **Execution engine** sends orders to Binance Testnet
4. **Dashboard** updates in real-time with system state

---

## ▶️ Build & Run

### 🔹 Requirements

* CMake ≥ 3.10
* MinGW / GCC (Windows)

### 🔹 Build

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### 🔹 Run

```bash
./hft_system.exe
```

---

## ⚠️ Important Notes

* Uses **Binance Spot Testnet** (no real funds involved)
* API keys are required but should **never be committed**
* This project is for **educational and system design purposes**

---

## 💡 Key Learnings

* Designing **low-latency systems in C++**
* Managing **multi-threaded pipelines**
* Building **modular trading infrastructure**
* Integrating with **real-world APIs**
* Handling **concurrency and synchronization**

---

## 🔮 Future Improvements

* Real-time market data via WebSocket
* Advanced order management (cancel/replace)
* Improved PnL tracking
* Latency benchmarking
* GUI-based dashboard

---

## 📌 Author

**Aman Yadav**
M.Tech – Sensors & IoT, IIT Jodhpur

---

## ⭐ If you found this useful

Give it a star ⭐ and feel free to connect!

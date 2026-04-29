# In-Memory Order Book Engine

## Overview

This project implements an in-memory limit order book for a single financial instrument using C++.

The engine supports:

* LIMIT orders
* MARKET orders
* Order matching using price-time priority
* Partial fills
* Order cancellation
* Aggregated order book display

The system processes orders from standard input and prints trade executions in real time.

---

## Features

### Supported Operations

* BUY and SELL orders
* LIMIT orders
* MARKET orders (`PRICE = 0`)
* Partial order fills
* Self-trade prevention
* CANCEL operation
* Final order book snapshot

---

## Input Format

### Regular Order

```text
ORDER_ID SIDE PRICE QUANTITY
```

Example:

```text
O1 BUY 100.50 10
```

### Market Order

Market orders are represented using:

```text
PRICE = 0
```

Example:

```text
O2 SELL 0 5
```

### Cancel Order

```text
CANCEL ORDER_ID
```

Example:

```text
CANCEL O1
```

---

## Trade Output Format

```text
TRADE BUY_ORDER SELL_ORDER PRICE QUANTITY
```

Example:

```text
TRADE O1 O2 100.50 5
```

---

## Design Decisions

### Data Structures Used

#### Bid Side

```cpp
std::map<double, std::deque<Order>, std::greater<double>>
```

* Maintains BUY orders sorted in descending price order
* Highest bid available at the top

#### Ask Side

```cpp
std::map<double, std::deque<Order>>
```

* Maintains SELL orders sorted in ascending price order
* Lowest ask available at the top

#### FIFO Matching

```cpp
std::deque<Order>
```

Used to maintain time priority at the same price level.

Orders arriving earlier are matched first.

---

## Matching Logic

The engine follows:

1. Price Priority
2. Time Priority (FIFO)

### BUY Order Matching

A BUY order matches when:

```text
Best Ask <= Buy Price
```

### SELL Order Matching

A SELL order matches when:

```text
Best Bid >= Sell Price
```

### Market Orders

Market orders ignore price checks and execute at the best available market price.

Remaining unmatched market quantity is discarded.

### Trade Price

Trades execute using the resting order price.

---

## Complexity Analysis

| Operation    | Complexity              |
| ------------ | ----------------------- |
| Insert Order | O(log N)                |
| Match Order  | O(number of fills)      |
| Cancel Order | O(N) within price level |
| Print Book   | O(levels)               |

---

## Edge Cases Handled

* Partial fills
* Multiple matches for a single order
* Empty order book
* Market order with no liquidity
* FIFO matching at same price
* Cancel nonexistent order
* Self-trade prevention

---

## Build Instructions

### Compile

```bash
g++ -std=c++17 src/*.cpp -o orderbook
```

### Run

```bash
./orderbook
```

### Run with Input File

```bash
./orderbook < input.txt
```

---

## Example

### Input

```text
O1 BUY 100.50 10
O2 BUY 100.50 5
O3 SELL 100.50 8
O4 SELL 99.00 20
CANCEL O2
```

### Output

```text
TRADE O1 O3 100.50 8
TRADE O1 O4 100.50 2

--- Book ---
ASK:
99.00 x 18
BID:
(empty)
```

---

## Trade-offs and Limitations

* The implementation prioritizes readability and correctness over advanced optimization.
* Cancel operations currently require linear traversal within a price level.
* Only a single instrument is supported.
* Persistence and multithreading are not implemented.

Possible future improvements:

* Multi-instrument support
* Faster cancel lookup using iterators
* Real-time best-bid-offer updates
* IOC/FOK order types
* Performance benchmarking

---

## Author

Priyanshu

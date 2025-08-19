# StockTradeSimulator

A C++ program that simulates a simplified stock market order matching system.  
This project was developed as part of the **CO4105/CO7105 Assignment 2** (worth 40% of the module mark).  

It demonstrates **file handling, STL containers, program design, and order matching logic**.

---

## 📌 Features
- Handles **buy** and **sell** orders from an input file.  
- Supports **limit orders** and **market orders**.  
- Matches orders using rules of **price, priority, and arrival time**.  
- Allows **partial execution** of orders (residual quantities remain pending).  
- Displays the **order book** after each input order is processed.  
- Saves all **executed transactions** and **unexecuted orders** into an output file.  

---

## 📂 Input Format
- First line: last traded price (floating-point number).  
- From second line onward: orders in the format  

```
<order_id> <B|S> <quantity> [price]
```

Examples:
```
ord001 B 100 9.75
ord003 S 100
ord004 S 100 10.25
```

- `B` = Buy, `S` = Sell  
- If no price is given, the order is a **market order**.  

---

## 📂 Output
- Console output: shows the **pending order book** and executed trades in a readable format.  
- File output: written to `output#.txt` (matching the input filename `input#.txt`).  

Example output file:
```
order ord001 20 shares purchased at price 1.25
order ord003 20 shares sold at price 1.25
order ord001 30 shares purchased at price 1.50
order ord004 30 shares sold at price 1.50
order ord004 40 shares unexecuted
order ord002 100 shares unexecuted
```

---

## ⚙️ Build Instructions
### Using g++
```bash
g++ -std=c++17 -O2 -o main main.cpp
```

### Run
```bash
./main input1.txt
```

The program will generate:
- Console output showing order book updates  
- `output1.txt` with execution and unexecuted order details  

---

## 🛠️ Implementation Notes
- Uses **STL containers** (`std::deque`, `std::vector`, `std::map`, etc.) to manage orders.  
- Orders are prioritized by:  
  1. Market orders before limit orders  
  2. Higher price (for buys) / Lower price (for sells)  
  3. Arrival order (FIFO for same price & type)  
- Execution price determined by assignment rules.  
- Floating-point prices handled with precision using `std::fixed << std::setprecision(2)`.  

---

## 👥 Authors
- [Vivek Shah](https://vivekshah.vercel.app/)

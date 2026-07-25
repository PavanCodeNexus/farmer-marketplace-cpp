# Farmer Marketplace & Crop Price Tracker

A console-based C++ application that lets farmers list their produce and buyers search, compare prices, and place orders — modeled on how local agricultural markets and government mandi price boards work.

## Why this project

Small farmers often lack a simple, centralized way to list produce and see what similar crops are selling for elsewhere. This project simulates that core idea — a lightweight marketplace with price tracking — using nothing but core C++ (no external database or GUI framework required).

## Features

- **List produce** — farmers add crop, location, quantity, and price per kg
- **Search** — by crop name or location (case-insensitive, partial match)
- **Sort by price** — see cheapest-to-costliest listings
- **Price statistics** — min / max / average price for any crop across all farmers listing it
- **Edit / delete listings**
- **Place orders** — buyers purchase from a listing; stock is reduced automatically, and a sold-out listing is removed
- **Order history** — view all past transactions
- **Data persistence** — listings and orders are saved to text files and reload automatically on the next run
- **Input validation** — rejects empty fields and invalid/negative numbers
- **Exception handling** — custom exceptions for insufficient stock and invalid listing numbers; corrupted data file lines are skipped with a warning instead of crashing the program

## Project structure

```
farmer_marketplace/
├── Produce.h        # Data class for one listing (crop, farmer, location, qty, price)
├── Order.h          # Data class for one completed transaction
├── Exceptions.h     # Custom exception classes (InsufficientStockException, InvalidListingException)
├── Marketplace.h    # Declares the Marketplace class interface
├── Marketplace.cpp  # All marketplace logic (add/search/sort/edit/delete/order/file I/O)
└── main.cpp         # Menu-driven entry point
```

## Concepts used

- Object-oriented design (encapsulation, classes interacting via composition)
- STL: `vector`, `sort` with lambda comparators, `stringstream`
- File I/O with `fstream` for persistence
- Custom exception classes derived from `std::runtime_error`, with `try`/`catch` across multiple layers
- Input validation and defensive programming

## Build & run

Requires a C++17-compatible compiler (g++ / MinGW).

```bash
g++ -std=c++17 -Wall -o marketplace main.cpp Marketplace.cpp
./marketplace        # Linux/Mac
marketplace.exe       # Windows
```

## Sample usage

```
=========================================
   FARMER MARKETPLACE & PRICE TRACKER
=========================================
 1.  Add new produce listing
 2.  View all listings
 3.  Search by crop
 4.  Search by location
 5.  Sort listings by price
 6.  View price statistics for a crop
 7.  Edit a listing
 8.  Delete a listing
 9.  Place an order (buy produce)
10.  View order history
11.  Save data now
 0.  Exit
```

## Possible future improvements

- Unit tests for core logic
- Replace flat text files with SQLite for structured storage
- Multi-user support with login/roles (farmer vs. buyer)
- REST API layer for a future web/mobile front-end

## Author

Pavan B C 
GitHub: [PavanCodeNexus](https://github.com/PavanCodeNexus)
"# farmer-marketplace-cpp" 

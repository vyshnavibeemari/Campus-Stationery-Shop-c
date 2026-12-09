# Inventory Management & Billing System (C)

A simple menu-driven console project using structures, arrays, functions and file handling.

## Build and run
    gcc -Wall -o inventory main.c
    ./inventory
(or use `make run`; on Windows with MinGW: `gcc main.c -o inventory.exe`)

## Features
- Add, view, search, update and delete products
- Shopping cart: add/remove items, stock checked before adding
- Bill generation (shown on screen and appended to `bills.txt`)
- Automatic stock update after checkout
- Low-stock alerts (threshold `LOW_STOCK` = 5, change in main.c)
- Best-seller ranking (bubble sort on units sold)

## Files
- `main.c`       - full source code
- `products.txt` - inventory data, format `id|name|price|quantity|sold` (sample data included)
- `bills.txt`    - created automatically when the first bill is generated
- `Makefile`     - optional build helper

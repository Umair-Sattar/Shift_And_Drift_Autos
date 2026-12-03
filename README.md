# Shift and Drift AUTOS

A menu-driven C++11 console application for managing a car showroom's employees
and vehicle inventory, with separate administrator and customer panels.

## Features

- Password-protected employee and vehicle inventory management.
- Employee add, view, search, update, and remove operations.
- Vehicle add, browse, rental-availability filtering, search, and removal.
- Customer vehicle discovery by model or company, with fuel/transmission filters
  and price sorting.
- Vehicle purchase and rental bills, plus a finance payment estimate.

## Build and run

Compile with a C++11-compatible compiler:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o shift-and-drift-autos
./shift-and-drift-autos
```

On Windows, run `shift-and-drift-autos.exe` after compiling with MinGW or MSVC.
The Windows build includes the console welcome delay; the application can also
be compiled on other platforms for development.

The administrator password for this demonstration program is `admin123`.
Change `ADMIN_PASSWORD` in `main.cpp` before using it outside a local demo.

Inventory and employee records are held in memory and reset when the program
exits.

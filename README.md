# E-Commerce & Courier Management System (C++)

A console-based inventory, order processing, and courier management application written in **C++**, built as an Object-Oriented Programming (OOP) project at the University of Bucharest.

## Features

- **Role-Based Interactive CLI:**
  - **Admin:** Add new products to the warehouse (`Ceas`, `SmartWatch`, `Bratara`) with input validation and view the full catalog with warranty details.
  - **Client:** Create Standard, B2B (`ComandaFirma`), or International (`ComandaInternationala`) orders with automatic AWB generation, real-time stock updates, promo code discounts (`Octa10`, `Student15`, `Info20`), and free shipping over 500 RON.
  - **Courier:** View all registered orders, update delivery statuses (`In Asteptare` → `In Depozit` → `Expediata` → `Livrata`), and generate an international customs report grouped by destination country.
- **Business Logic & Safety:**
  - Prevents modifying orders once marked as `Livrata` (`std::runtime_error`).
  - Automatically restores product stock if an empty order is canceled.
  - Validates positive prices and non-negative stock quantities using exception handling.

## OOP Concepts & Architecture

- **Multi-Level Inheritance & Polymorphism:** Abstract base class `Produs` (`luni_garantie() = 0`) extended by `Ceas` → `SmartWatch` and `Bijuterie` → `Bratara`; base `Comanda` extended by `ComandaFirma` and `ComandaInternationala`.
- **Design Patterns:** **Singleton** pattern implemented for the centralized `Curier` manager (`SameDay`).
- **Generic Programming:** Custom template container `Gestiune<T>` for warehouse inventory management.
- **RTTI & STL:** Uses `dynamic_cast` and `std::map` to filter international orders and aggregate package counts by country, alongside `std::vector` for dynamic collections.
- **Operator Overloading:** Custom implementations for `<<`, `>>`, `+=`, `<`, and copy assignment (`=`).

## Tech Stack

- **Language:** C++17
- **Standard Library:** STL (`vector`, `map`, `string`, `stdexcept`, `iostream`)

## How to Compile & Run

1. Clone the repository:
   ```bash
   git clone [https://github.com/octasuciu245/Ecommerce-Courier-System-CPP.git](https://github.com/octasuciu245/Ecommerce-Courier-System-CPP.git)
   cd Ecommerce-Courier-System-CPP
   ```
2. Compile the source file (using `g++`):
   ```bash
   g++ -std=c++17 proiect.cpp -o ecommerce_app
   ```
3. Run the application:
   - On Windows:
     ```bash
     ecommerce_app.exe
     ```
   - On Linux/macOS:
     ```bash
     ./ecommerce_app
     ```

## Author

**Octavian-Constantin Suciu** — Computer Science Student, University of Bucharest

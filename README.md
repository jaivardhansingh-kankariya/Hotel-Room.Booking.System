# Hotel Room Booking System

A console-based Hotel Room Booking System developed in **C++** as an Object-Oriented Programming (OOPS) lab project.

The project manages hotel rooms, guest bookings, room-specific tariff calculations, checkout invoices, and booking records. It demonstrates core OOPS concepts through a small, working application.

## Features

- Create and register Normal, AC, and Suite rooms.
- Store guest details and associate a guest with a booked room.
- Search for a room using its room number.
- Display all registered rooms and their availability.
- Book an available room and reject duplicate bookings.
- Release a booked room and prevent releasing an already available room.
- Calculate tariffs according to the room category and number of nights.
- Generate a checkout invoice with a demonstration GST calculation.
- Save checkout records to `bookings.txt`.
- Handle invalid booking-night input using C++ exception handling.


## Limitations

The current version of the Hotel Room Booking System is designed as a basic console-based application for demonstrating Object-Oriented Programming concepts. It has the following limitations:

- **Limited Room Inventory:** Only three rooms are currently registered in the system. The hotel supports a maximum capacity of 50 room pointers, but rooms cannot be added dynamically through the menu.

- **Guest Name Input:** The current input method accepts only single-word guest names. Names containing spaces are not supported.

- **Basic Input Validation:** Input validation is limited. Non-numeric input in numeric fields may cause unexpected program behaviour.

- **Limited Data Persistence:** Booking summaries are stored in a text file (`bookings.txt`), but previous booking records are not loaded when the application restarts. Room availability and guest information are maintained only during the current execution.

- **Basic Guest Management:** The system stores only guest ID, name, and phone number. It does not provide a separate guest database or guest record management functionality.

- **No Date-Based Reservations:** The system calculates room charges based on the number of nights but does not manage check-in dates, check-out dates, or future reservations.

- **Fixed Tax Rate:** A GST rate of 5% is used for demonstration purposes and cannot be configured by the user.

- **Limited Room Management:** Users cannot dynamically add, modify, or remove room details through the application menu.

- **Basic Billing:** Invoices are displayed in the console and booking summaries are stored in a text file. PDF invoice generation is not supported.

- **Single-User Application:** The system is designed for a single user and does not support simultaneous access by multiple users.

## Future Improvements

These limitations can be addressed in future versions by introducing database integration, improved input validation, dynamic room management, date-based reservations, configurable billing, and a graphical user interface.


## Room Categories and Tariff Rules

| Room type | Tariff calculation |
|---|---|
| Normal Room | Base rate × nights |
| AC Room | (Base rate + AC service charge) × nights |
| Suite Room | (Base rate + AC service charge + suite charge) × nights |

Example rates used during testing:

| Room | Base rate | Additional charges | Three-night tariff |
|---|---:|---:|---:|
| Normal (101) | ₹1,000 | None | ₹3,000 |
| AC (102) | ₹1,000 | AC: ₹200 | ₹3,600 |
| Suite (103) | ₹1,000 | AC: ₹200, Suite: ₹500 | ₹5,100 |

The checkout invoice currently applies **5% GST as a project demonstration rate**. This is a configurable example for the project, not a statement of the tax rate applicable to every real hotel booking.

## OOPS Concepts Demonstrated

- **Classes and objects:** `Guest`, `Room`, `ACRoom`, `suiteRoom`, and `Hotel`.
- **Encapsulation:** Guest data members are private and accessed through public methods.
- **Inheritance:** `ACRoom` inherits from `Room`; `suiteRoom` inherits from `ACRoom`.
- **Multilevel inheritance:** `Room → ACRoom → suiteRoom`.
- **Function overriding:** Derived room classes override `calculateTariff()`.
- **Runtime polymorphism:** Base-class `Room*` pointers refer to derived room objects and invoke virtual tariff methods.
- **Constructors:** Default and parameterized constructors initialize objects.
- **Virtual functions and virtual destructor:** Used in the `Room` base class.
- **Exception handling:** `try`, `throw`, and `catch` handle invalid night counts.
- **File handling:** `ofstream` appends checkout details to `bookings.txt`.

## Class Overview

| Class | Responsibility |
|---|---|
| `Guest` | Stores and displays guest details. |
| `Room` | Stores room details and handles booking, release, availability, and base tariff calculation. |
| `ACRoom` | Adds an AC service charge and overrides tariff calculation. |
| `suiteRoom` | Adds a suite charge and overrides tariff calculation. |
| `Hotel` | Registers rooms, searches rooms, manages bookings and releases, and performs checkout and billing. |

## Project Files

```text
Hotel-Room-Booking-System/
├── main.cpp
├── README.md
├── .gitignore
└── bookings.txt       # Generated/appended when a checkout is completed
```

`bookings.txt` is created by the program when a checkout record is successfully saved.

## Requirements

- A C++ compiler such as `g++`
- Windows PowerShell, Command Prompt, or another terminal

## Compile and Run

From the project directory:

```bash
g++ main.cpp -o main.exe
.\main.exe
```

On Linux or macOS:

```bash
g++ main.cpp -o main
./main
```

## Verification Performed — 7 December 2026

The integrated test run completed successfully using `g++` and covered:

1. Creating and registering three room types.
2. Displaying all registered rooms.
3. Finding a room by room number.
4. Calculating Normal, AC, and Suite tariffs.
5. Demonstrating runtime polymorphism through `Room*` pointers.
6. Creating and displaying guest details.
7. Booking a room and displaying its guest.
8. Rejecting a duplicate booking.
9. Handling a request for a non-existent room.
10. Checking out an AC room for three nights and generating an invoice.
11. Rejecting checkout for a room that is already available.
12. Catching an exception for zero nights.
13. Releasing a room and checking the final room availability.

### Sample Checkout Invoice

For AC Room 102 for three nights:

```text
========== HOTEL INVOICE ==========
Room Number: 102
Number of Nights: 3
Room Charges: Rs. 3600.00
GST (5%): Rs. 180.00
Final Amount: Rs. 3780.00
===================================
Booking record saved.
Checkout successful. Room released.
```

## Development Log

### 5 December 2026
- Created the initial `Guest` and `Room` classes.
- Added default and parameterized constructors.
- Implemented guest detail input and display methods.
- Implemented room display, booking, release, and availability checks.

### 6 December 2026
- Added `ACRoom` and `suiteRoom` using inheritance.
- Implemented room-specific tariff calculations through function overriding.
- Added and tested the virtual tariff function.

### 7 December 2026
- Implemented the `Hotel` management class.
- Added room registration, room searching, and display of all rooms.
- Added booking and release operations through the `Hotel` class.
- Implemented checkout, tariff calculation, invoice generation, and room release.
- Added demonstration GST calculation and booking-history file handling.
- Added exception handling for invalid night counts.
- Tested runtime polymorphism using base-class pointers.
- Ran an integrated test covering the main project features successfully.

---
**Author:** Jaivardhan Singh Rathore
**Project:** Hotel Room Booking System  
**Language:** C++  
**Project type:** OOPS Lab Project
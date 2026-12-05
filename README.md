# Hotel Room Booking & Tariff Engine

A C++ console-based OOPS lab project for managing hotel rooms, guest bookings, room tariffs, and checkout invoices.

> **Status:** In development  
> **Language:** C++  
> **Project type:** OOPS Lab Project

## Project Overview

The goal is to build a hotel room booking system that demonstrates core Object-Oriented Programming concepts in C++.

Planned room categories:

- **Normal Room** – basic room tariff.
- **AC Room** – base tariff plus AC power charges.
- **Suite Room** – AC room tariff plus lounge and butler service charges.

## OOPS Concepts

The project is intended to demonstrate:

- Classes and objects
- Encapsulation
- Constructors and constructor chaining
- Multilevel inheritance
- Function overriding
- Virtual functions and runtime polymorphism
- Arrays of objects / base-class pointers
- Exception handling
- File handling

## Planned Class Structure

```text
Guest

Room
└── ACRoom
    └── SuiteRoom

Hotel
```

## Current Class Status

| Class | Responsibility | Status |
|---|---|---|
| `Guest` | Stores guest ID, name, and phone number | Implemented |
| `Room` | Stores room details, guest assignment, availability, and base tariff | Implemented |
| `ACRoom` | Adds AC charges and overrides tariff calculation | Planned |
| `SuiteRoom` | Adds lounge and butler charges; extends `ACRoom` | Planned |
| `Hotel` | Manages rooms, bookings, checkout, invoices, and booking records | Planned |

## Current Progress

### Day 1 – Core class design

- [x] Created the `Guest` class.
- [x] Added private guest data members: `guestId`, `guestName`, and `phone`.
- [x] Added default and parameterized constructors.
- [x] Added input and display methods.
- [x] Added getter methods for guest ID and name.
- [x] Created the `Room` base class.
- [x] Added room number, base rate, availability, and current guest data.
- [x] Added default and parameterized constructors.
- [x] Added virtual `calculateTariff(int nights)` for future runtime polymorphism.
- [x] Added room display, booking, release, and availability methods.
- [x] Added a virtual destructor.
- [x] Reviewed the room testing checklist.

**Next session:**
- Test the `Room` class in `main()`.
- Implement the `ACRoom` derived class.
- Practise constructor chaining and function overriding.

## Planned Features

- Display all rooms and their availability.
- Book an available room for a guest.
- Prevent double booking.
- Release rooms after checkout.
- Calculate tariffs according to room category and number of nights.
- Generate checkout invoices with tax.
- Handle invalid room numbers and unavailable rooms using exceptions.
- Save and display booking history using `bookings.txt`.

## Build and Run

Compile using a C++ compiler:

```bash
g++ main.cpp -o hotel
```

Run on Windows:

```bash
hotel.exe
```

Run on Linux/macOS:

```bash
./hotel
```

## Repository Structure

```text
Hotel-Room-Booking-System/
├── main.cpp
├── README.md
└── .gitignore
```

The structure may change as the project grows.

## Development Log

Progress will be updated after each development session, including completed classes, concepts practised, tests performed, and next steps.

## Author

**JAIVARDHAN**  
C++ | Object-Oriented Programming

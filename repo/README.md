# 🏟️ Air University Sports Complex Management System

A console-based **C++** application for managing members, sport bookings, and equipment at a university sports complex. Built as a Programming Fundamentals semester project, it uses simple file I/O (CSV) for persistent storage — no external database required.

## ✨ Features

- **🔐 Login System** — Access is restricted with a username/password check (3 attempts allowed).
- **👥 Member Management** — Register members with auto-assigned IDs and view all members in a formatted table.
- **📅 Booking Management** — Create bookings for Basketball, Badminton, or Football, with automatic **clash detection** (no double-booking the same sport/date/time). View or cancel bookings.
- **🏀 Equipment Management** — Issue sport equipment to members and process returns, including a **damage fine system** (500 PKR fine for damaged items).
- **💾 Data Persistence** — All data (members, bookings, equipment) is saved to and loaded from CSV files (`members.csv`, `bookings.csv`, `equipment.csv`) on every change and at startup.

## 🛠️ Tech Stack

- **Language:** C++ (Standard Library only — `iostream`, `fstream`, `string`, `iomanip`)
- **Storage:** Plain CSV files, no external dependencies

## 📂 Project Structure

```
.
├── src/
│   └── main.cpp              # Full application source code
├── docs/
│   └── project-explanation.pdf   # Project write-up / documentation
└── README.md
```

> Data files (`members.csv`, `bookings.csv`, `equipment.csv`) are created automatically in the working directory the first time you add a record, and are not tracked in this repo.

## 🚀 Getting Started

### Prerequisites

A C++ compiler such as **g++** (MinGW-w64 / MSYS2 on Windows, or the default `g++` on Linux/macOS).

### Build

```bash
g++ src/main.cpp -o sports_management_system
```

### Run

```bash
./sports_management_system
```

### Default Login

```
Username: admin
Password: 1234
```

> ⚠️ These credentials are hardcoded for demonstration purposes only — this is an academic project and not intended for production or handling real user data.

## 📖 Usage Example

1. Log in with `admin` / `1234`.
2. Register a member (e.g., name "Ali Raza", phone "03001234567").
3. Create a booking for that member — e.g., Badminton on `20-12-2025` at `15:00` for `60` minutes.
4. Issue equipment (e.g., a Badminton Kit) to the same member.
5. Return the equipment and mark it as damaged → a 500 PKR fine is automatically applied.
6. Use the "Show" menu options to review members, bookings, and equipment records at any time.

## 👨‍💻 Authors

This was a group project for the Programming Fundamentals course at Air University:

- Muhammad Hussain Awan
- Muhammad Shafay
- Syed Muhammad Wahaj Hussain Tirmizi

## 📄 License

This project is licensed under the [MIT License](LICENSE).

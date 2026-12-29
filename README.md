# Hotel Booking System

A C++17 console application for managing hotel rooms, customer bookings, invoices, and reports. It uses CSV and text files for local data storage.

## Features

- Add, edit, remove, and view rooms
- Create, search, and filter bookings
- Check out or cancel bookings
- Validate customer details and booking dates
- Print and save invoices
- View dashboard and daily booking/revenue reports
- Export room, booking, and revenue data to CSV
- Back up local data files
- Record recent activity in an audit log

## Requirements

- A C++17 compiler
- CMake 3.16 or newer (recommended)

## Build and run

From the project root, configure and build with CMake:

```powershell
cmake -S . -B build
cmake --build build
```

Run the executable from the project root so the relative `data/`, `exports/`, and `backups/` paths resolve correctly.

On Windows with a single-configuration generator such as MinGW:

```powershell
.\build\hotel.exe
```

With Visual Studio's multi-configuration generator:

```powershell
.\build\Debug\hotel.exe
```

On Linux or macOS:

```bash
./build/hotel
```

## Data files

The application stores rooms, bookings, customers, invoices, and activity records under `data/`. CSV exports are written to `exports/`, and backups are written to `backups/`.

## Project layout

```text
include/       C++ headers
src/           Application entry point and implementation
  main.cpp     Program entry point
  app.cpp      Main menu and application setup
  models/      Room, customer, booking, and invoice models
  modules/     Room, booking, report, and export features
  utils/       Validation, file handling, date/time, and console UI
data/          Local application data
exports/       Generated CSV reports
backups/       Data backups
```

## Demo

To showcase the app, run it in a terminal and demonstrate room management, creating a booking, viewing its invoice, and exporting a report. Add a screenshot or short recording here when available.

## Notes

This is a local console application. It does not include a web interface or hosted booking service.

## Demo Test

g++ -std=c++17 -Iinclude src/main.cpp src/app.cpp src/models/*.cpp src/modules/*.cpp src/utils/*.cpp -o hotel.exe
.\hotel.exe
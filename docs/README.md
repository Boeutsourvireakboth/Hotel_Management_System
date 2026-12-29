# Sunrise Hotel Booking System

A professional C++17 console hotel management system demonstrating
OOP, modular architecture, file persistence, CSV/Excel export,
and reporting.

## Features
- Room management: add / update / delete / search / sort / validate
- Booking system with auto IDs, duplicate detection, date validation
- Invoice generation with 10% tax (saved to `data/invoice_history.txt`)
- Check-out & cancel with room freeing
- Search & filter bookings (by name, ID, type, active)
- Excel/CSV export with timestamps for rooms, bookings, revenue
- Dashboard + Daily Report + Recent Activity (audit log)
- Backup of all data to `backups/<timestamp>/`
- Colored UI, confirmations, safe input handling

## Folder Structure
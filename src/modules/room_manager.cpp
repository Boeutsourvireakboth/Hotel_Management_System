#include "modules/room_manager.hpp"
#include "utils/ui.hpp"
#include "utils/file_handler.hpp"
#include "utils/validation.hpp"
#include <iostream>
#include <iomanip>
#include <algorithm>

RoomManager::RoomManager(std::string path) : dataPath(std::move(path)) { load(); }

void RoomManager::load() {
    rooms.clear();
    for (const auto& l : fh::readLines(dataPath))
        if (!l.empty()) rooms.push_back(Room::fromCSV(l));
}

bool RoomManager::save() const {
    std::vector<std::string> lines;
    for (const auto& r : rooms) lines.push_back(r.toCSV());
    return fh::writeLines(dataPath, lines);
}

Room* RoomManager::find(const std::string& id) {
    for (auto& r : rooms) if (r.id == id) return &r;
    return nullptr;
}

bool RoomManager::add(const Room& r) {
    if (find(r.id)) return false;                // duplicate
    rooms.push_back(r);
    return save();
}

bool RoomManager::update(const std::string& id, const std::string& type, double price) {
    auto* r = find(id);
    if (!r) return false;
    r->type = type; r->price = price;
    return save();
}

bool RoomManager::remove(const std::string& id) {
    auto it = std::remove_if(rooms.begin(), rooms.end(),
                             [&](const Room& r){ return r.id == id; });
    if (it == rooms.end()) return false;
    rooms.erase(it, rooms.end());
    return save();
}

int RoomManager::availableCount() const {
    int n = 0;
    for (const auto& r : rooms) if (r.isAvailable) ++n;
    return n;
}

void RoomManager::menu() {
    int c;
    do {
        ui::header("ROOM MANAGEMENT");
        std::cout << "1. Add Room\n"
                  << "2. Update Room\n"
                  << "3. Delete Room\n"
                  << "4. View All Rooms\n"
                  << "5. Search Room by ID\n"
                  << "6. Sort Rooms (by price)\n"
                  << "0. Back\n";
        ui::line('-');
        c = ui::readInt("Choose: ", 0, 6);

        if (c == 1) {
            std::string id = ui::readLineRequired("Room ID: ");
            if (!validation::isValidRoomId(id)) { ui::error("Invalid room ID (alphanumeric only)."); continue; }
            if (find(id)) { ui::error("Room ID already exists."); continue; }
            std::string type = ui::readLineRequired("Type (Single/Double/Suite): ");
            if (!validation::isValidType(type)) { ui::error("Invalid type."); continue; }
            double price = ui::readDouble("Price per night ($): ", 0.01, 100000.0);
            if (add(Room(id, type, price, true))) ui::success("Room added.");
            else ui::error("Failed to save room.");
        }
        else if (c == 2) {
            std::string id = ui::readLineRequired("Room ID to update: ");
            if (!find(id)) { ui::error("Room not found."); continue; }
            std::string type = ui::readLineRequired("New type: ");
            if (!validation::isValidType(type)) { ui::error("Invalid type."); continue; }
            double price = ui::readDouble("New price ($): ", 0.01, 100000.0);
            if (update(id, type, price)) ui::success("Room updated.");
            else ui::error("Failed to update.");
        }
        else if (c == 3) {
            std::string id = ui::readLineRequired("Room ID to delete: ");
            if (!find(id)) { ui::error("Room not found."); continue; }
            if (!ui::confirm("Delete room " + id + "?")) { ui::info("Cancelled."); continue; }
            if (remove(id)) ui::success("Room deleted.");
            else ui::error("Failed to delete.");
        }
        else if (c == 4) {
            ui::header("ROOM LIST");
            std::cout << std::left << std::setw(10) << "ID" << std::setw(12) << "Type"
                      << std::setw(12) << "Price" << std::setw(12) << "Status\n";
            ui::line('-');
            for (const auto& r : rooms) r.display();
            int avail = availableCount();
            if (avail <= 2) ui::warning("Low availability: only " + std::to_string(avail) + " room(s) free.");
            ui::pause();
        }
        else if (c == 5) {
            std::string id = ui::readLineRequired("Room ID: ");
            if (auto* r = find(id)) { r->display(); } else ui::error("Not found.");
            ui::pause();
        }
        else if (c == 6) {
            std::sort(rooms.begin(), rooms.end(),
                      [](const Room& a, const Room& b){ return a.price < b.price; });
            ui::success("Rooms sorted by price (ascending).");
            save();
            ui::pause();
        }
    } while (c != 0);
}
#pragma once
#include "models/room.hpp"
#include <vector>
#include <string>

class RoomManager {
    std::vector<Room> rooms;
    std::string dataPath;
public:
    explicit RoomManager(std::string path);
    void load();
    bool save() const;

    std::vector<Room>& all() { return rooms; }
    const std::vector<Room>& all() const { return rooms; }

    Room* find(const std::string& id);
    bool add(const Room& r);
    bool update(const std::string& id, const std::string& type, double price);
    bool remove(const std::string& id);
    int availableCount() const;

    // Interactive UI
    void menu();
};
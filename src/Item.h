// Item.h - one lost/found record.
#ifndef ITEM_H
#define ITEM_H

#include <sstream>
#include <string>

struct Item {
    int id = 0;
    std::string name;
    std::string category;
    std::string location;
    std::string date;
    std::string status;
};

// Turns one CSV line into an Item. Returns false if the line is invalid.
inline bool parseItem(std::string line, Item &item) {
    if (!line.empty() && line.back() == '\r') line.pop_back();

    std::stringstream ss(line);
    std::string idText;
    if (!std::getline(ss, idText, ',')) return false;
    if (!std::getline(ss, item.name, ',')) return false;
    if (!std::getline(ss, item.category, ',')) return false;
    if (!std::getline(ss, item.location, ',')) return false;
    if (!std::getline(ss, item.date, ',')) return false;
    if (!std::getline(ss, item.status, ',')) return false;

    try {
        item.id = std::stoi(idText);
    } catch (...) {
        return false;
    }
    return true;
}

#endif

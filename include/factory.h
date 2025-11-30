#pragma once
#include "npc.h"
#include <memory>

class NPCFactory {
public:
    std::shared_ptr<NPC> createNPC(const std::string& type, 
                                 const std::string& name, 
                                 int x, int y) {
        if (type == "Dragon") {
            return std::make_shared<Dragon>(name, x, y);
        } else if (type == "Toad") {
            return std::make_shared<Toad>(name, x, y);
        } else if (type == "Knight") {
            return std::make_shared<Knight>(name, x, y);
        }
        return nullptr;
    }
};
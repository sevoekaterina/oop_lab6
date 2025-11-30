#pragma once
#include "npc.h"
#include "observer.h"
#include <vector>
#include <memory>

class BattleVisitor {
private:
    int range;
    std::vector<std::shared_ptr<BattleObserver>> observers;

public:
    BattleVisitor(int range) : range(range) {}

    void addObserver(std::shared_ptr<BattleObserver> observer) {
        observers.push_back(observer);
    }

    void notifyObservers(const std::string& event) {
        for (auto& observer : observers) {
            observer->onBattleEvent(event);
        }
    }

    bool visitDragon(Dragon* dragon, NPC* other) {
        if (other->getType() == "Knight") {
            notifyObservers("Дракон " + dragon->getName() + " убит рыцарем " + other->getName());
            return true; // Дракон погибает от рыцаря
        } else if (other->getType() == "Toad") {
            notifyObservers("Дракон " + dragon->getName() + " съеден жабой " + other->getName());
            return true; // Дракон съеден жабой
        }
        return false;
    }

    bool visitToad(Toad* toad, NPC* other) {
        if (other->getType() == "Toad") {
            notifyObservers("Жаба " + toad->getName() + " съедена другой жабой " + other->getName());
            return true; // Жаба съедает другую жабу
        }
        // Жаба съедает всех остальных, но не погибает сама
        if (other->getType() != "Toad") {
            notifyObservers("Жаба " + toad->getName() + " съедает " + other->getType() + " " + other->getName());
        }
        return false; // Жаба никогда не погибает (кроме случаев с другой жабой)
    }

    bool visitKnight(Knight* knight, NPC* other) {
        if (other->getType() == "Dragon") {
            notifyObservers("Рыцарь " + knight->getName() + " убит драконом " + other->getName());
            return true; // Рыцарь погибает от дракона
        } else if (other->getType() == "Toad") {
            notifyObservers("Рыцарь " + knight->getName() + " съеден жабой " + other->getName());
            return true; // Рыцарь съеден жабой
        }
        return false;
    }
};
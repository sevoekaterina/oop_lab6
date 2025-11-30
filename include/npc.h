#include <iostream>
#include <memory>
#include <vector>
#include <cmath>
#include <algorithm>
#include <fstream>
#include "include/npc.h"
#include "include/factory.h"
#include "include/visitor.h"
#include "include/observer.h"

class DungeonEditor {
private:
    std::vector<std::shared_ptr<NPC>> npcs;
    std::shared_ptr<BattleObserver> consoleObserver;
    std::shared_ptr<BattleObserver> fileObserver;
    NPCFactory factory;

public:
    DungeonEditor() {
        consoleObserver = std::make_shared<ConsoleObserver>();
        fileObserver = std::make_shared<FileObserver>("log.txt");
    }

    void addNPC(const std::string& type, const std::string& name, int x, int y) {
        if (x < 0 || x > 500 || y < 0 || y > 500) {
            std::cout << "Координаты должны быть в диапазоне 0-500\n";
            return;
        }
        
        auto npc = factory.createNPC(type, name, x, y);
        if (npc) {
            npcs.push_back(npc);
            std::cout << "Добавлен " << type << " '" << name << "' в (" << x << ", " << y << ")\n";
        } else {
            std::cout << "Неизвестный тип NPC: " << type << "\n";
        }
    }

    void saveToFile(const std::string& filename) {
        std::ofstream file(filename);
        if (!file) {
            std::cout << "Ошибка открытия файла для записи\n";
            return;
        }

        for (const auto& npc : npcs) {
            file << npc->getType() << " " << npc->getName() << " " 
                 << npc->getX() << " " << npc->getY() << "\n";
        }
        std::cout << "Сохранено " << npcs.size() << " NPC в файл " << filename << "\n";
    }

    void loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file) {
            std::cout << "Ошибка открытия файла для чтения\n";
            return;
        }

        npcs.clear();
        std::string type, name;
        int x, y;

        while (file >> type >> name >> x >> y) {
            auto npc = factory.createNPC(type, name, x, y);
            if (npc) {
                npcs.push_back(npc);
            }
        }
        std::cout << "Загружено " << npcs.size() << " NPC из файла " << filename << "\n";
    }

    void printNPCs() {
        std::cout << "\n=== СПИСОК NPC ===\n";
        for (const auto& npc : npcs) {
            std::cout << npc->getType() << " '" << npc->getName() 
                      << "' в (" << npc->getX() << ", " << npc->getY() << ")\n";
        }
        std::cout << "Всего: " << npcs.size() << " NPC\n\n";
    }

    void battleMode(int range) {
        std::cout << "=== РЕЖИМ БОЯ (дальность: " << range << ") ===\n";
        
        BattleVisitor visitor(range);
        visitor.addObserver(consoleObserver);
        visitor.addObserver(fileObserver);

        // Создаем копию для безопасного удаления
        auto npcsCopy = npcs;
        
        for (size_t i = 0; i < npcsCopy.size(); ++i) {
            if (!npcsCopy[i]) continue;
            
            for (size_t j = i + 1; j < npcsCopy.size(); ++j) {
                if (!npcsCopy[j]) continue;
                
                // Проверяем расстояние
                double distance = std::sqrt(
                    std::pow(npcsCopy[i]->getX() - npcsCopy[j]->getX(), 2) +
                    std::pow(npcsCopy[i]->getY() - npcsCopy[j]->getY(), 2)
                );

                if (distance <= range) {
                    bool firstDies = npcsCopy[i]->accept(visitor, npcsCopy[j].get());
                    bool secondDies = npcsCopy[j]->accept(visitor, npcsCopy[i].get());

                    // Удаляем погибших NPC
                    if (firstDies) {
                        removeNPC(npcsCopy[i]->getName());
                    }
                    if (secondDies) {
                        removeNPC(npcsCopy[j]->getName());
                    }
                }
            }
        }
    }

private:
    void removeNPC(const std::string& name) {
        npcs.erase(
            std::remove_if(npcs.begin(), npcs.end(),
                [&](const std::shared_ptr<NPC>& npc) {
                    return npc->getName() == name;
                }),
            npcs.end()
        );
    }
};

void printMenu() {
    std::cout << "\n=== РЕДАКТОР ПОДЗЕМЕЛЬЯ ===\n";
    std::cout << "1. Добавить NPC\n";
    std::cout << "2. Сохранить в файл\n";
    std::cout << "3. Загрузить из файла\n";
    std::cout << "4. Показать всех NPC\n";
    std::cout << "5. Боевой режим\n";
    std::cout << "6. Выход\n";
    std::cout << "Выберите опцию: ";
}

int main() {
    DungeonEditor editor;
    int choice;

    do {
        printMenu();
        std::cin >> choice;
        std::cin.ignore(); // Очищаем буфер

        switch (choice) {
            case 1: {
                std::string type, name;
                int x, y;

                std::cout << "Тип NPC (Dragon/Toad/Knight): ";
                std::getline(std::cin, type);
                std::cout << "Имя: ";
                std::getline(std::cin, name);
                std::cout << "Координата X (0-500): ";
                std::cin >> x;
                std::cout << "Координата Y (0-500): ";
                std::cin >> y;

                editor.addNPC(type, name, x, y);
                break;
            }
            case 2: {
                std::string filename;
                std::cout << "Имя файла для сохранения: ";
                std::cin >> filename;
                editor.saveToFile(filename);
                break;
            }
            case 3: {
                std::string filename;
                std::cout << "Имя файла для загрузки: ";
                std::cin >> filename;
                editor.loadFromFile(filename);
                break;
            }
            case 4:
                editor.printNPCs();
                break;
            case 5: {
                int range;
                std::cout << "Дальность боя: ";
                std::cin >> range;
                editor.battleMode(range);
                break;
            }
            case 6:
                std::cout << "Выход из программы\n";
                break;
            default:
                std::cout << "Неверный выбор\n";
        }
    } while (choice != 6);

    return 0;
}
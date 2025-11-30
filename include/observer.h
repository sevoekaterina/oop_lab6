#pragma once
#include <iostream>
#include <fstream>
#include <memory>
#include <string>

class BattleObserver {
public:
    virtual ~BattleObserver() = default;
    virtual void onBattleEvent(const std::string& event) = 0;
};

class ConsoleObserver : public BattleObserver {
public:
    void onBattleEvent(const std::string& event) override {
        std::cout << "[БОЙ] " << event << std::endl;
    }
};

class FileObserver : public BattleObserver {
private:
    std::ofstream logFile;

public:
    FileObserver(const std::string& filename) {
        logFile.open(filename, std::ios::app);
    }

    ~FileObserver() {
        if (logFile.is_open()) {
            logFile.close();
        }
    }

    void onBattleEvent(const std::string& event) override {
        if (logFile.is_open()) {
            logFile << "[БОЙ] " << event << std::endl;
        }
    }
};
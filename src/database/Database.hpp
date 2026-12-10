#pragma once

#include <sqlite3.h>

#include <string>
#include <vector>

#include "../domain/PriceHistory.hpp"

class Database
{
private:
    sqlite3* m_db = nullptr;

public:
    Database() = default;
    ~Database();

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    bool open(const std::string& path);
    void close();

    bool execute(const std::string& sql);

    // Database initialization
    bool initializeSchema();
    bool insertDemoData();

    // Data retrieval
    std::vector<std::string> getServiceNames();
    PriceHistory getPriceHistory(const std::string& service_name);
};

#include "Database.hpp"

#include <iostream>

Database::~Database()
{
    close();
}

bool Database::open(const std::string& path)
{
    if (sqlite3_open(path.c_str(), &m_db) != SQLITE_OK)
    {
        std::cerr << "Database error: "
                  << (m_db ? sqlite3_errmsg(m_db) : "Unable to allocate database")
                  << '\n';

        close();
        return false;
    }

    std::cout << "Database opened successfully.\n";

    return execute("PRAGMA foreign_keys = ON;");
}

void Database::close()
{
    if (m_db != nullptr)
    {
        sqlite3_close(m_db);
        m_db = nullptr;
    }
}

bool Database::execute(const std::string& sql)
{
    if (m_db == nullptr)
        return false;

    char* error_message = nullptr;

    int result = sqlite3_exec(
        m_db,
        sql.c_str(),
        nullptr,
        nullptr,
        &error_message
    );

    if (result != SQLITE_OK)
    {
        std::cerr << "SQL error: "
                  << (error_message ? error_message : "Unknown error")
                  << '\n';

        sqlite3_free(error_message);
        return false;
    }

    return true;
}

// --------------------------------------------------
// DATABASE SCHEMA
// --------------------------------------------------

bool Database::initializeSchema()
{
    const std::string sql = R"(
        CREATE TABLE IF NOT EXISTS services
        (
            service_id INTEGER PRIMARY KEY,
            name TEXT NOT NULL UNIQUE
        );

        CREATE TABLE IF NOT EXISTS service_prices
        (
            service_id INTEGER NOT NULL,
            year INTEGER NOT NULL,
            price REAL NOT NULL CHECK (price >= 0),

            PRIMARY KEY (service_id, year),

            FOREIGN KEY (service_id)
                REFERENCES services(service_id)
                ON DELETE CASCADE
        );
    )";

    if (!execute(sql))
        return false;

    std::cout << "Database schema initialized.\n";

    return true;
}

// --------------------------------------------------
// DEMONSTRATION DATA
// --------------------------------------------------

bool Database::insertDemoData()
{
    const char* insert_service_sql =
        "INSERT OR IGNORE INTO services(name) VALUES(?);";

    const char* find_service_sql =
        "SELECT service_id FROM services WHERE name = ?;";

    const char* insert_price_sql =
        "INSERT OR IGNORE INTO service_prices"
        "(service_id, year, price) VALUES(?, ?, ?);";

    sqlite3_stmt* insert_service = nullptr;
    sqlite3_stmt* find_service = nullptr;
    sqlite3_stmt* insert_price = nullptr;

    if (sqlite3_prepare_v2(
            m_db, insert_service_sql, -1,
            &insert_service, nullptr) != SQLITE_OK)
        return false;

    if (sqlite3_prepare_v2(
            m_db, find_service_sql, -1,
            &find_service, nullptr) != SQLITE_OK)
    {
        sqlite3_finalize(insert_service);
        return false;
    }

    if (sqlite3_prepare_v2(
            m_db, insert_price_sql, -1,
            &insert_price, nullptr) != SQLITE_OK)
    {
        sqlite3_finalize(insert_service);
        sqlite3_finalize(find_service);
        return false;
    }

    struct DemoService
    {
        std::string name;
        std::vector<int> years;
        std::vector<double> prices;
    };

    const std::vector<DemoService> demo_services =
    {
        {
            "Stand standard",
            {2022, 2023, 2024, 2025, 2026},
            {1200, 1250, 1300, 1350, 1450}
        },
        {
            "Stand premium",
            {2022, 2023, 2024, 2025, 2026},
            {2000, 2100, 2200, 2300, 2500}
        },
        {
            "Electricite",
            {2022, 2023, 2024, 2025, 2026},
            {100, 110, 110, 120, 130}
        }
    };

    bool success = true;

    for (const DemoService& service : demo_services)
    {
        // Insert service if it does not exist.
        sqlite3_bind_text(
            insert_service, 1,
            service.name.c_str(), -1,
            SQLITE_TRANSIENT
        );

        if (sqlite3_step(insert_service) != SQLITE_DONE)
        {
            success = false;
            break;
        }

        sqlite3_reset(insert_service);
        sqlite3_clear_bindings(insert_service);

        // Retrieve its ID.
        sqlite3_bind_text(
            find_service, 1,
            service.name.c_str(), -1,
            SQLITE_TRANSIENT
        );

        int result = sqlite3_step(find_service);

        if (result != SQLITE_ROW)
        {
            success = false;
            break;
        }

        int service_id = sqlite3_column_int(find_service, 0);

        sqlite3_reset(find_service);
        sqlite3_clear_bindings(find_service);

        // Insert historical prices.
        for (std::size_t i = 0; i < service.years.size(); ++i)
        {
            sqlite3_bind_int(insert_price, 1, service_id);
            sqlite3_bind_int(insert_price, 2, service.years[i]);
            sqlite3_bind_double(insert_price, 3, service.prices[i]);

            if (sqlite3_step(insert_price) != SQLITE_DONE)
            {
                success = false;
                break;
            }

            sqlite3_reset(insert_price);
            sqlite3_clear_bindings(insert_price);
        }

        if (!success)
            break;
    }

    sqlite3_finalize(insert_service);
    sqlite3_finalize(find_service);
    sqlite3_finalize(insert_price);

    if (success)
        std::cout << "Demo data inserted.\n";

    return success;
}

// --------------------------------------------------
// RETRIEVE SERVICE NAMES
// --------------------------------------------------

std::vector<std::string> Database::getServiceNames()
{
    std::vector<std::string> names;

    const char* sql =
        "SELECT name FROM services ORDER BY name;";

    sqlite3_stmt* statement = nullptr;

    if (sqlite3_prepare_v2(
            m_db, sql, -1,
            &statement, nullptr) != SQLITE_OK)
        return names;

    while (sqlite3_step(statement) == SQLITE_ROW)
    {
        const unsigned char* text =
            sqlite3_column_text(statement, 0);

        if (text != nullptr)
            names.emplace_back(
                reinterpret_cast<const char*>(text)
            );
    }

    sqlite3_finalize(statement);

    return names;
}

// --------------------------------------------------
// RETRIEVE PRICE HISTORY
// --------------------------------------------------

PriceHistory Database::getPriceHistory(
    const std::string& service_name)
{
    PriceHistory history;
    history.service_name = service_name;

    const char* sql = R"(
        SELECT sp.year, sp.price
        FROM service_prices AS sp
        JOIN services AS s
            ON s.service_id = sp.service_id
        WHERE s.name = ?
        ORDER BY sp.year;
    )";

    sqlite3_stmt* statement = nullptr;

    if (sqlite3_prepare_v2(
            m_db, sql, -1,
            &statement, nullptr) != SQLITE_OK)
        return history;

    sqlite3_bind_text(
        statement, 1,
        service_name.c_str(), -1,
        SQLITE_TRANSIENT
    );

    while (sqlite3_step(statement) == SQLITE_ROW)
    {
        history.years.push_back(
            static_cast<double>(
                sqlite3_column_int(statement, 0)
            )
        );

        history.prices.push_back(
            sqlite3_column_double(statement, 1)
        );
    }

    sqlite3_finalize(statement);

    return history;
}

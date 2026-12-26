#ifndef BOOKMANAGER_HPP
#define BOOKMANAGER_HPP

#include "Types.hpp"
#include "FileStore.hpp"
#include "Session.hpp"
#include "FinanceManager.hpp"
#include "LogManager.hpp"
#include <string>
#include <vector>

class BookManager {
private:
    FileStore& store;
    Session& session;
    FinanceManager& finance;
    LogManager& logger;

public:
    BookManager(FileStore& store, Session& session, FinanceManager& finance, LogManager& logger);

    std::vector<Book> showBooks(const char* field, const char* value);
    long long buy(const char* isbn, int quantity);
    bool select(const char* isbn);
    bool modify(const std::vector<std::string>& args);
    bool import(const int quantity, const char* totalCost);
};

#endif // BOOKMANAGER_HPP
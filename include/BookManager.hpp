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
public:
    BookManager(FileStore& store, Session& session, FinanceManager& finance, LogManager& logger);

    std::vector<Book> showBooks(const std::string& filterType, const std::string& filterValue) const;
    bool buy(const std::string& isbn, int quantity);
    bool select(const std::string& isbn);
    bool modify(const std::string& field, const std::string& value);
    bool import(const int quantity, long long totalCostCents);

private:
    FileStore& store;
    Session& session;
    FinanceManager& finance;
    LogManager& logger;
};

#endif // BOOKMANAGER_HPP
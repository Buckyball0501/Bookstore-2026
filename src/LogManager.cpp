#include "LogManager.hpp"
#include <iostream>
#include <iomanip>

#define RESET "\033[0m"
#define BOLD "\033[1m"
#define DIM "\033[2m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define PURPLE "\033[35m"
#define CYAN "\033[36m"
#define WHITE "\033[37m"

namespace {
void printLine(int width = 72) {
    std::cout << DIM << std::string(width, '-') << RESET << "\n";
}

std::string padRight(const std::string& s, size_t w) {
    if (s.size() >= w) return s;
    return s + std::string(w - s.size(), ' ');
}
}

LogManager::LogManager(FileStore& store) : store(store) {}

void LogManager::appendOperation(const Operation& operation) {
    store.appendOperation(operation);
}

std::vector<Operation> LogManager::getOperations() {
    return store.getAllOperations();
}

void LogManager::reportEmployee() {
    std::cout << "\n" << BOLD << CYAN
              << "╔══════════════════════════════════════════════════════════════════════╗\n"
              << "║                         EMPLOYEE WORK REPORT                         ║\n"
              << "╚══════════════════════════════════════════════════════════════════════╝"
              << RESET << "\n";
    std::cout << BOLD << WHITE
              << padRight("USER", 14)
              << padRight("ACTION", 14)
              << "OBJECT" << RESET << "\n";
    printLine();
    auto operations = getOperations();
    for (const auto& operation : operations) {
        std::cout << YELLOW << padRight(operation.userID, 14) << RESET
                  << GREEN << padRight(operation.type, 14) << RESET
                  << BLUE << operation.object << RESET
                  << "\n";
    }
    printLine();
}

void LogManager::log() {
    std::cout << "\n" << BOLD << PURPLE
              << "╔══════════════════════════════════════════════════════════════════════╗\n"
              << "║                            SYSTEM LOG                                ║\n"
              << "╚══════════════════════════════════════════════════════════════════════╝"
              << RESET << "\n";
    std::cout << BOLD << WHITE << "OPERATIONS" << RESET << "\n";
    std::cout << BOLD << WHITE
              << padRight("USER", 14)
              << padRight("ACTION", 14)
              << "OBJECT" << RESET << "\n";
    printLine();
    auto operations = getOperations();
    for (const auto& operation : operations) {
        std::cout << YELLOW << padRight(operation.userID, 14) << RESET
                  << GREEN << padRight(operation.type, 14) << RESET
                  << BLUE << operation.object << RESET
                  << "\n";
    }
    printLine();
    std::cout << BOLD << WHITE << "TRANSACTIONS" << RESET << "\n";
    std::cout << BOLD << WHITE
              << padRight("TYPE", 8)
              << padRight("ISBN", 24)
              << padRight("QTY", 8)
              << "AMOUNT" << RESET << "\n";
    printLine();
    auto transactions = store.getAllTransactions();
    for (const auto& transaction : transactions) {
        std::cout << (transaction.type == 'I' ? GREEN : RED) << padRight(std::string(1, transaction.type), 8) << RESET
                  << CYAN << padRight(transaction.isbn, 24) << RESET
                  << padRight(std::to_string(transaction.quantity), 8)
                  << std::fixed << std::setprecision(2)
                  << transaction.amountCents / 100.0
                  << "\n";
    }
    printLine();
}
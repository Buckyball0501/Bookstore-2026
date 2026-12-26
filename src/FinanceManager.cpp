#include "FinanceManager.hpp"
#include <iostream>
#include <iomanip>

#define RESET "\033[0m"
#define BOLD "\033[1m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define CYAN "\033[36m"

FinanceManager::FinanceManager(FileStore& store) : store(store) {}

void FinanceManager::appendTransaction(const Transaction& transaction) {
    store.appendTransaction(transaction);
}

std::vector<Transaction> FinanceManager::getTransactions() {
    return store.getAllTransactions();
}

void FinanceManager::showFinance(int count, bool hasCount) {
    auto transactions = getTransactions();
    int n = hasCount ? count : transactions.size();
    if (hasCount && count == 0) {
        std::cout << "\n";
        return;
    }
    if (hasCount && count > transactions.size()) {
        std::cout << "Invalid\n";
        return;
    }
    long long income = 0, expense = 0;
    for (int i = transactions.size() - n; i < transactions.size(); i++) {
        if (transactions[i].type == 'B') income += transactions[i].amountCents;
        else expense += transactions[i].amountCents;
    }
    std::cout << "+ " << std::fixed << std::setprecision(2) << income / 100.0 << " - " << expense / 100.0 << "\n";
}

void FinanceManager::reportFinance() {
    auto transactions = getTransactions();
    std::cout << "\n" << BOLD << CYAN
              << "╔══════════════════════════════════════════════════════════════════════╗\n"
              << "║                           FINANCE REPORT                             ║\n"
              << "╚══════════════════════════════════════════════════════════════════════╝"
              << RESET << "\n";
    long long income = 0, expense = 0;
    for (const auto& transaction : transactions) {
        std::cout << (transaction.type == 'I' ? GREEN : RED)
                  << (transaction.type == 'I' ? "IMPORT" : "BUY   ")
                  << RESET << " | "
                  << transaction.isbn << " | "
                  << transaction.quantity << " | "
                  << std::fixed << std::setprecision(2)
                  << transaction.amountCents / 100.0 << "\n";
        if (transaction.type == 'B') income += transaction.amountCents;
        else expense += transaction.amountCents;
    }
    std::cout << "----------------------------------------------------------------------\n";
    std::cout << "TOTAL INCOME : " << std::fixed << std::setprecision(2) << income / 100.0 << "\n";
    std::cout << "TOTAL EXPENSE: " << expense / 100.0 << "\n";
    std::cout << "PROFIT       : " << (income - expense) / 100.0 << "\n";
}
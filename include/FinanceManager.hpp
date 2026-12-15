#ifndef FINANCEMANAGER_HPP
#define FINANCEMANAGER_HPP

#include "Types.hpp"
#include "FileStore.hpp"
#include <vector>

class FinanceManager {
public:
    explicit FinanceManager(FileStore& store);

    void appendTransaction(const Transaction& transaction);
    std::vector<Transaction> getTransactions() const;
    void showFinance(int count, bool countProvided) const;
    void reportFinance() const;

private:
    FileStore& store;
};

#endif // FINANCEMANAGER_HPP
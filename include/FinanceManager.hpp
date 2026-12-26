#ifndef FINANCEMANAGER_HPP
#define FINANCEMANAGER_HPP

#include "Types.hpp"
#include "FileStore.hpp"
#include <vector>

class FinanceManager {
private:
    FileStore& store;
    
public:
    explicit FinanceManager(FileStore& store);

    void appendTransaction(const Transaction& transaction);
    std::vector<Transaction> getTransactions();
    void showFinance(int count, bool countProvided);
    void reportFinance();
};

#endif // FINANCEMANAGER_HPP
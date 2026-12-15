#ifndef FILESTORE_HPP
#define FILESTORE_HPP

#include "Types.hpp"
#include <string>
#include <vector>
#include <fstream>

class FileStore {
public:
    FileStore();
    ~FileStore();

    void init();

    bool loadAccount(const std::string& userID, Account& out);
    bool saveAccount(const Account& account);
    bool deleteAccount(const std::string& userID);

    bool loadBook(const std::string& isbn, Book& out);
    bool saveBook(const Book& book);
    std::vector<Book> getAllBooks() const;

    void appendTransaction(const Transaction& transaction);
    std::vector<Transaction> getAllTransactions() const;

    void appendOperation(const Operation& operation);
    std::vector<Operation> getAllOperations() const;

private:
    std::string accountFile;
    std::string bookFile;
    std::string transactionFile;
    std::string operationFile;
    std::string metaFile;
};

#endif // FILESTORE_HPP
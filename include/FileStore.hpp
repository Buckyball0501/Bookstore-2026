#ifndef FILESTORE_HPP
#define FILESTORE_HPP

#include "Types.hpp"
#include <iostream>
#include <vector>
#include <fstream>

template<class T, int info_len = 8>
class MemoryRiver {
private:
    std::fstream file;
    std::string fileName;
    int sizeofT = sizeof(T);
    void ensureOpen() {
        if (!file.is_open()) {
            file.open(fileName, std::ios::in | std::ios::out | std::ios::binary);
            if (!file.is_open()) {
                std::ofstream out(fileName, std::ios::binary | std::ios::trunc);
                out.close();
                file.open(fileName, std::ios::in | std::ios::out | std::ios::binary);
            }
        }
    }

public:
    MemoryRiver() = default;
    explicit MemoryRiver(const std::string& fn) : fileName(fn) {
        ensureOpen();
    }
    ~MemoryRiver() {
        if (file.is_open()) file.close();
    }

    void open(const std::string& fn) {
        if (file.is_open()) file.close();
        fileName = fn;
        ensureOpen();
    }

    void initialise(const std::string& fn = "") {
        if (!fn.empty()) fileName = fn;
        if (file.is_open()) file.close();
        std::ofstream out(fileName, std::ios::binary | std::ios::trunc);
        int tmp = 0;
        for (int i = 0; i < info_len; i++) {
            out.write(reinterpret_cast<char*>(&tmp), sizeof(int));
        }
        out.close();
        ensureOpen();
    }

    void get_info(int& tmp, int n) {
        if (n > info_len) return;
        ensureOpen();
        file.seekg((n - 1) * sizeof(int), std::ios::beg);
        file.read(reinterpret_cast<char*>(&tmp), sizeof(int));
    }

    void write_info(int tmp, int n) {
        if (n > info_len) return;
        ensureOpen();
        file.seekp((n - 1) * sizeof(int), std::ios::beg);
        file.write(reinterpret_cast<char *>(&tmp), sizeof(int));
    }

    int  write(T& t) {
        ensureOpen();
        file.seekp(0, std::ios::end);
        int index = static_cast<int>(file.tellp());
        file.write(reinterpret_cast<char *>(&t), sizeof(T));
        file.flush();
        return index;
    }

    void update(T& t, int index) {
        ensureOpen();
        file.seekp(index, std::ios::beg);
        file.write(reinterpret_cast<char *>(&t), sizeof(T));
        file.flush();
    }

    void read(T& t, int index) {
        ensureOpen();
        file.seekg(index, std::ios::beg);
        file.read(reinterpret_cast<char *>(&t), sizeof(T));
    }
};

struct Entry {
    char key[65];
    int offset;
};

struct BlockNode {
    int prev;
    int next;
    int count;
    Entry entries[128];
};

struct BlockIndexEntry {
    Entry maxEntry;
    int blockIndex;
};

class BlockListIndex {
private:
    std::string fileName;
    MemoryRiver<BlockNode> river;
    int firstBlock = 0, lastBlock = 0, totalEntries = 0, blockCount = 0;
    bool cacheValid = false;
    int cacheIndex = 0;
    BlockNode cacheBlock;
    std::vector<BlockIndexEntry> indexEntry;

    static int cmpEntry(const Entry& a, const Entry& b);
    int lowerBound(const BlockNode& block, const Entry& target) const;
    void cacheFlush();
    void readBlock(BlockNode& block, int index);
    void writeBlock(BlockNode& block, int index);
    int allocBlock(BlockNode& block);
    void rebuildIndex();
    void splitBlock(int blockIndex);
    void mergeWithNext(int blockIndex);
    void flushInfo();
    void updateIndexMaxEntry(int blockIndex, const Entry& newMax);
    void insertIndexAfter(int blockIndex, int newBlockIndex, const Entry& newMax);
    int locateBlockForEntry(const Entry& target);
    int locateBlockForKey(const char* key);

public:
    BlockListIndex() = default;
    explicit BlockListIndex(const std::string& fileName);
    ~BlockListIndex();

    void init(const std::string& fileName);
    void insert(const char* key, int offset);
    void erase(const char* key, int offset);
    std::vector<int> find(const char* key);
    std::vector<Entry> getAll();
};

class FileStore {
private:
    MemoryRiver<Account> accountRiver;
    MemoryRiver<Book> bookRiver;
    MemoryRiver<Transaction> transactionRiver;
    MemoryRiver<Operation> operationRiver;
    BlockListIndex userIndex;
    BlockListIndex isbnIndex;
    BlockListIndex nameIndex;
    BlockListIndex authorIndex;
    BlockListIndex keywordIndex;
    std::string accountFile = "accounts.dat";
    std::string bookFile = "books.dat";
    std::string userIdxFile = "user.idx";
    std::string isbnIdxFile = "isbn.idx";
    std::string nameIdxFile = "name.idx";
    std::string authorIdxFile = "author.idx";
    std::string keywordIdxFile = "keyword.idx";
    std::string transactionFile = "transactions.dat";
    std::string operationFile = "operations.dat";
    std::string metaFile = "meta.dat";
    void indexBook(const Book& book, int offset);
    void unindexBook(const Book& book);

public:
    FileStore();
    ~FileStore();

    void init();

    bool loadAccount(const char* userID, Account& out);
    bool saveAccount(const Account& account);
    bool deleteAccount(const char* userID);
    bool accountExists(const char* userID);
    std::vector<Account> getAllAccounts();

    bool loadBook(const char* isbn, Book& out);
    bool saveBook(const Book& book);
    bool deleteBook(const char* isbn);
    std::vector<Book> getAllBooks();
    std::vector<Book> findBooksByField(const char* field, const char* value);

    void appendTransaction(const Transaction& transaction);
    std::vector<Transaction> getAllTransactions();

    void appendOperation(const Operation& operation);
    std::vector<Operation> getAllOperations();
};

#endif // FILESTORE_HPP
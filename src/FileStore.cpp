#include "FileStore.hpp"
#include <cstring>
#include <algorithm>

template class MemoryRiver<Account>;
template class MemoryRiver<Book>;
template class MemoryRiver<Transaction>;
template class MemoryRiver<Operation>;
template class MemoryRiver<BlockNode>;

int BlockListIndex::cmpEntry(const Entry& a, const Entry& b) {
    if (strcmp(a.key, b.key)) return strcmp(a.key, b.key);
    return (a.offset < b.offset) ? -1 : (a.offset > b.offset ? 1 : 0);
}

int BlockListIndex::lowerBound(const BlockNode& block, const Entry& target) const {
    int l = 0, r = block.count;
    while (l < r) {
        int mid = (l + r) / 2;
        if (cmpEntry(block.entries[mid], target) < 0) l = mid + 1;
        else r = mid;
    }
    return l;
}

void BlockListIndex::cacheFlush() {
    if (cacheValid) {
        river.update(cacheBlock, cacheIndex);
        cacheValid = false;
    }
}

void BlockListIndex::readBlock(BlockNode& block, int index) {
    if (cacheValid && cacheIndex == index) {
        block = cacheBlock;
        return;
    }
    cacheFlush();
    river.read(block, index);
}

void BlockListIndex::writeBlock(BlockNode& block, int index) {
    cacheValid = true;
    cacheIndex = index;
    cacheBlock = block;
}

int BlockListIndex::allocBlock(BlockNode& block) {
    int index = river.write(block);
    blockCount++;
    return index;
}

void BlockListIndex::flushInfo() {
    cacheFlush();
    river.write_info(firstBlock, 1);
    river.write_info(lastBlock, 2);
    river.write_info(totalEntries, 3);
    river.write_info(blockCount, 4);
}

void BlockListIndex::rebuildIndex() {
    indexEntry.clear();
    int cur = firstBlock;
    while (cur != 0) {
        BlockNode block{};
        readBlock(block, cur);
        if (block.count > 0) {
            BlockIndexEntry e;
            e.maxEntry = block.entries[block.count - 1];
            e.blockIndex = cur;
            indexEntry.push_back(e);
        }
        cur = block.next;
    }
}

void BlockListIndex::updateIndexMaxEntry(int blockIndex, const Entry& newMax) {
    for (int i = 0; i < indexEntry.size(); i++) {
        if (indexEntry[i].blockIndex == blockIndex) {
            indexEntry[i].maxEntry = newMax;
            return;
        }
    }
}

void BlockListIndex::insertIndexAfter(int blockIndex, int newBlockIndex, const Entry& newMax) {
    for (int i = 0; i < indexEntry.size(); i++) {
        if (indexEntry[i].blockIndex == blockIndex) {
            BlockIndexEntry e;
            e.maxEntry = newMax;
            e.blockIndex = newBlockIndex;
            indexEntry.insert(indexEntry.begin() + i + 1, e);
            return;
        }
    }
    BlockIndexEntry e;
    e.maxEntry = newMax;
    e.blockIndex = newBlockIndex;
    indexEntry.push_back(e);
}

int BlockListIndex::locateBlockForEntry(const Entry& target) {
    if (indexEntry.empty()) return 0;
    int l = 0, r = indexEntry.size();
    while (l < r) {
        int mid = (l + r) >> 1;
        if (cmpEntry(indexEntry[mid].maxEntry, target) < 0) l = mid + 1;
        else r = mid;
    }
    if (l == indexEntry.size()) return indexEntry.back().blockIndex;
    return indexEntry[l].blockIndex;
}

int BlockListIndex::locateBlockForKey(const char* key) {
    if (indexEntry.empty()) return 0;
    int l = 0, r = indexEntry.size();
    while (l < r) {
        int mid = (l + r) >> 1;
        if (std::strcmp(indexEntry[mid].maxEntry.key, key) < 0) l = mid + 1;
        else r = mid;
    }
    if (l == indexEntry.size()) return indexEntry.back().blockIndex;
    return indexEntry[l].blockIndex;
}

void BlockListIndex::splitBlock(int blockIndex) {
    BlockNode block{};
    readBlock(block, blockIndex);
    int mid = block.count / 2;
    BlockNode remainder{};
    remainder.prev = blockIndex;
    remainder.next = block.next;
    remainder.count = block.count - mid;
    for (int i = 0; i < remainder.count; i++) {
        remainder.entries[i] = block.entries[mid + i];
    }
    block.count = mid;
    int remainderIndex = allocBlock(remainder);
    block.next = remainderIndex;
    writeBlock(block, blockIndex);
    updateIndexMaxEntry(blockIndex, block.entries[block.count - 1]);
    insertIndexAfter(blockIndex, remainderIndex, remainder.entries[remainder.count - 1]);
    if (remainder.next != 0) {
        BlockNode nextBlock{};
        readBlock(nextBlock, remainder.next);
        nextBlock.prev = remainderIndex;
        writeBlock(nextBlock, remainder.next);
    } else {
        lastBlock = remainderIndex;
    }
    flushInfo();
}

void BlockListIndex::mergeWithNext(int blockIndex) {
    BlockNode block{};
    readBlock(block, blockIndex);
    if (block.next == 0) return;
    BlockNode next{};
    readBlock(next, block.next);
    if (block.count + next.count > 128) return;
    int nextIndex = block.next;
    for (int i = 0; i < next.count; i++) {
        block.entries[block.count + i] = next.entries[i];
    }
    block.count += next.count;
    block.next = next.next;
    writeBlock(block, blockIndex);
    updateIndexMaxEntry(blockIndex, block.entries[block.count - 1]);
    for (int i = 0; i < indexEntry.size(); i++) {
        if (indexEntry[i].blockIndex == nextIndex) {
            indexEntry.erase(indexEntry.begin() + i);
            break;
        }
    }
    if (next.next != 0) {
        BlockNode nextNext{};
        readBlock(nextNext, next.next);
        nextNext.prev = blockIndex;
        writeBlock(nextNext, next.next);
    } else {
        lastBlock = blockIndex;
    }
    flushInfo();
}

void BlockListIndex::init(const std::string& fn) {
    fileName = fn;
    std::ifstream check(fileName, std::ios::binary);
    bool exists = check.good() && check.peek() != EOF;
    check.close();
    if (!exists) {
        river.initialise(fileName);
        firstBlock = lastBlock = totalEntries = blockCount = 0;
        flushInfo();
    } else {
        river.open(fileName);
        river.get_info(firstBlock, 1);
        river.get_info(lastBlock, 2);
        river.get_info(totalEntries, 3);
        river.get_info(blockCount, 4);
        rebuildIndex();
    }
}

void BlockListIndex::insert(const char* key, int offset) {
    Entry target{};
    std::strcpy(target.key, key);
    target.offset = offset;
    if (firstBlock == 0) {
        BlockNode block{};
        block.prev = block.next = 0;
        block.count = 1;
        block.entries[0] = target;
        int index = allocBlock(block);
        firstBlock = lastBlock = index;
        blockCount = 1;
        totalEntries = 1;
        cacheValid = false;
        indexEntry.clear();
        BlockIndexEntry e;
        e.maxEntry = target;
        e.blockIndex = index;
        indexEntry.push_back(e);
        flushInfo();
        return;
    }
    int blockIndex = locateBlockForEntry(target);
    BlockNode block{};
    readBlock(block, blockIndex);
    if (block.count == 128) {
        splitBlock(blockIndex);
        blockIndex = locateBlockForEntry(target);
        readBlock(block, blockIndex);
    }
    int pos = lowerBound(block, target);
    if (pos < block.count && cmpEntry(block.entries[pos], target) == 0) return;
    for (int i = block.count; i > pos; i--) {
        block.entries[i] = block.entries[i - 1];
    }
    block.entries[pos] = target;
    block.count++;
    writeBlock(block, blockIndex);
    totalEntries++;
    updateIndexMaxEntry(blockIndex, block.entries[block.count - 1]);
    flushInfo();
}

void BlockListIndex::erase(const char* key, int offset) {
    if (firstBlock == 0) return;
    Entry target{};
    std::strcpy(target.key, key);
    target.offset = offset;
    int blockIndex = locateBlockForEntry(target);
    BlockNode block{};
    readBlock(block, blockIndex);
    int pos = lowerBound(block, target);
    if (pos >= block.count || cmpEntry(block.entries[pos], target) != 0) return;
    for (int i = pos; i < block.count - 1; i++) {
        block.entries[i] = block.entries[i + 1];
    }
    block.count--;
    writeBlock(block, blockIndex);
    totalEntries--;
    if (block.count > 0) updateIndexMaxEntry(blockIndex, block.entries[block.count - 1]);
    if (block.count < 32) mergeWithNext(blockIndex);
    flushInfo();
}

std::vector<int> BlockListIndex::find(const char* key) {
    std::vector<int> res;
    if (firstBlock == 0) return res;
    int cur = locateBlockForKey(key);
    while (cur != 0) {
        BlockNode block{};
        readBlock(block, cur);
        for (int i = 0; i < block.count; i++) {
            int c = std::strcmp(block.entries[i].key, key);
            if (c < 0) continue;
            if (c > 0) return res;
            res.push_back(block.entries[i].offset);
        }
        cur = block.next;
    }
    return res;
}

std::vector<Entry> BlockListIndex::getAll() {
    std::vector<Entry> res;
    if (firstBlock == 0) return res;
    int cur = firstBlock;
    while (cur != 0) {
        BlockNode block{};
        readBlock(block, cur);
        for (int i = 0; i < block.count; i++) {
            res.push_back(block.entries[i]);
        }
        cur = block.next;
    }
    return res;
}

BlockListIndex::BlockListIndex(const std::string& fileName) : fileName(fileName) {}
BlockListIndex::~BlockListIndex() {
    cacheFlush();
}

FileStore::FileStore() {}
FileStore::~FileStore() {}

void FileStore::init() {
    auto initRiver = [](auto& river, const std::string& file) {
        std::ifstream check(file, std::ios::binary);
        bool exists = check.good() && check.peek() != EOF;
        check.close();
        if (!exists) river.initialise(file);
        else river.open(file);
    };
    initRiver(accountRiver, accountFile);
    initRiver(bookRiver, bookFile);
    initRiver(transactionRiver, transactionFile);
    initRiver(operationRiver, operationFile);
    userIndex.init(userIdxFile);
    isbnIndex.init(isbnIdxFile);
    nameIndex.init(nameIdxFile);
    authorIndex.init(authorIdxFile);
    keywordIndex.init(keywordIdxFile);
}

bool FileStore::loadAccount(const char* userID, Account& out) {
    auto offsets = userIndex.find(userID);
    if (offsets.empty()) return false;
    accountRiver.read(out, offsets[0]);
    return true;
}

bool FileStore::saveAccount(const Account& account) {
    Account tmp = account;
    int offset = accountRiver.write(tmp);
    userIndex.insert(tmp.userID, offset);
    return true;
}

bool FileStore::deleteAccount(const char* userID) {
    auto offsets = userIndex.find(userID);
    if (offsets.empty()) return false;
    for (int offset : offsets) {
        Account a{};
        accountRiver.read(a, offset);
        userIndex.erase(a.userID, offset);
    }
    return true;
}

bool FileStore::accountExists(const char* userID) {
    return !userIndex.find(userID).empty();
}

std::vector<Account> FileStore::getAllAccounts() {
    std::vector<Account> res;
    auto entries = userIndex.getAll();
    for (const auto& e : entries) {
        Account a{};
        accountRiver.read(a, e.offset);
        res.push_back(a);
    }
    return res;
}

bool FileStore::loadBook(const char* isbn, Book& out) {
    auto offsets = isbnIndex.find(isbn);
    if (offsets.empty()) return false;
    bookRiver.read(out, offsets[0]);
    return true;
}

void FileStore::indexBook(const Book& book, int offset) {
    isbnIndex.insert(book.isbn, offset);
    nameIndex.insert(book.name, offset);
    authorIndex.insert(book.author, offset);
    std::string kws = book.keyword;
    std::string cur;
    for (char c : kws) {
        if (c == '|') {
            if (!cur.empty()) keywordIndex.insert(cur.c_str(), offset);
            cur.clear();
        } else cur.push_back(c);
    }
    if (!cur.empty()) keywordIndex.insert(cur.c_str(), offset);
}

void FileStore::unindexBook(const Book& book) {
    auto offsets = isbnIndex.find(book.isbn);
    for (int offset : offsets) {
        isbnIndex.erase(book.isbn, offset);
        nameIndex.erase(book.name, offset);
        authorIndex.erase(book.author, offset);
        std::string kws = book.keyword;
        std::string cur;
        for (char c : kws) {
            if (c == '|') {
                if (!cur.empty()) keywordIndex.erase(cur.c_str(), offset);
                cur.clear();
            } else cur.push_back(c);
        }
        if (!cur.empty()) keywordIndex.erase(cur.c_str(), offset);
    }
}

bool FileStore::saveBook(const Book& book) {
    Book tmp = book;
    int offset = bookRiver.write(tmp);
    indexBook(tmp, offset);
    return true;
}

bool FileStore::deleteBook(const char* isbn) {
    Book b{};
    if (!loadBook(isbn, b)) return false;
    unindexBook(b);
    return true;
}

std::vector<Book> FileStore::getAllBooks() {
    std::vector<Book> res;
    auto entries = isbnIndex.getAll();
    for (const auto& e : entries) {
        Book b{};
        bookRiver.read(b, e.offset);
        res.push_back(b);
    }
    std::sort(res.begin(), res.end(), [](const Book& x, const Book& y) {
        return std::strcmp(x.isbn, y.isbn) < 0;
    });
    return res;
}

std::vector<Book> FileStore::findBooksByField(const char* field, const char* value) {
    std::vector<int> offsets;
    if (std::strcmp(field, "ISBN") == 0) offsets = isbnIndex.find(value);
    else if (std::strcmp(field, "name") == 0) offsets = nameIndex.find(value);
    else if (std::strcmp(field, "author") == 0) offsets = authorIndex.find(value);
    else if (std::strcmp(field, "keyword") == 0) offsets = keywordIndex.find(value);
    std::vector<Book> res;
    for (int off : offsets) {
        Book b{};
        bookRiver.read(b, off);
        res.push_back(b);
    }
    std::sort(res.begin(), res.end(), [](const Book& x, const Book& y) {
        return std::strcmp(x.isbn, y.isbn) < 0;
    });
    return res;
}

void FileStore::appendTransaction(const Transaction& transaction) {
    Transaction t = transaction;
    transactionRiver.write(t);
}

std::vector<Transaction> FileStore::getAllTransactions() {
    std::vector<Transaction> res;
    std::ifstream in(transactionFile, std::ios::binary);
    if (!in.good()) return res;
    in.seekg(8 * sizeof(int), std::ios::beg);
    Transaction t{};
    while (in.read(reinterpret_cast<char*>(&t), sizeof(Transaction))) res.push_back(t);
    return res;
}

void FileStore::appendOperation(const Operation& operation) {
    Operation op = operation;
    operationRiver.write(op);
}

std::vector<Operation> FileStore::getAllOperations() {
    std::vector<Operation> res;
    std::ifstream in(operationFile, std::ios::binary);
    if (!in.good()) return res;
    in.seekg(8 * sizeof(int), std::ios::beg);
    Operation op{};
    while (in.read(reinterpret_cast<char*>(&op), sizeof(Operation))) res.push_back(op);
    return res;
}
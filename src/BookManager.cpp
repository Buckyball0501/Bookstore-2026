#include "BookManager.hpp"
#include <cstring>
#include <algorithm>

BookManager::BookManager(FileStore& store, Session& session, FinanceManager& finance, LogManager& logger)
    : store(store), session(session), finance(finance), logger(logger) {}

std::vector<Book> BookManager::showBooks(const char* field, const char* value) {
    if (field == nullptr || value == nullptr || field[0] == '\0') {
        return store.getAllBooks();
    }
    return store.findBooksByField(field, value);
}

bool BookManager::buy(const char* isbn, int quantity) {
    if (quantity <= 0) return false;
    Book book{};
    if (!store.loadBook(isbn, book)) return false;
    if (book.stock < quantity) return false;
    book.stock -= quantity;
    store.deleteBook(isbn);
    store.saveBook(book);
    Transaction transaction{};
    transaction.type = 'B';
    std::strcpy(transaction.isbn, isbn);
    transaction.quantity = quantity;
    transaction.amountCents = book.priceCents * quantity;
    finance.appendTransaction(transaction);
    Operation operation{};
    std::strcpy(operation.userID, session.currentUser().c_str());
    std::strcpy(operation.type, "buy");
    std::strcpy(operation.object, isbn);
    logger.appendOperation(operation);
    return true;
}

bool BookManager::select(const char* isbn) {
    Book book{};
    if (!store.loadBook(isbn, book)) {
        std::strcpy(book.isbn, isbn);
        book.priceCents = 0;
        book.stock = 0;
        store.saveBook(book);
    }
    session.selectBook(isbn);
    Operation operation{};
    std::strcpy(operation.userID, session.currentUser().c_str());
    std::strcpy(operation.type, "select");
    std::strcpy(operation.object, isbn);
    logger.appendOperation(operation);
    return true;
}

bool BookManager::modify(const std::vector<std::string>& args) {
    if (!session.hasSelectedBook()) return false;
    std::string oldIsbn = session.selectedBook();
    Book book{};
    if (!store.loadBook(oldIsbn.c_str(), book)) return false;
    bool hasIsbn = false;
    std::string newIsbn;
    for (int i = 0; i + 1 < args.size(); i += 2) {
        const std::string& field = args[i];
        const std::string& value = args[i + 1];
        if (field == "ISBN") {
            if (value == oldIsbn) return false;
            hasIsbn = true;
            newIsbn = value;
            std::strcpy(book.isbn, value.c_str());
        } else if (field == "name") {
            std::strcpy(book.name, value.c_str());
        } else if (field == "author") {
            std::strcpy(book.author, value.c_str());
        } else if (field == "keyword") {
            std::strcpy(book.keyword, value.c_str());
        } else if (field == "price") {
            book.priceCents = static_cast<long long>(std::stod(value) * 100);
        } else {
            return false;
        }
    }
    store.deleteBook(oldIsbn.c_str());
    store.saveBook(book);
    if (hasIsbn) {
        session.selectBook(newIsbn.c_str());
    }
    return true;
}

bool BookManager::import(int quantity, long long totalCostCents) {
    if (quantity <= 0 || totalCostCents <= 0) return false;
    if (!session.hasSelectedBook()) return false;
    std::string isbn = session.selectedBook();
    Book book{};
    if (!store.loadBook(isbn.c_str(), book)) return false;
    book.stock += quantity;
    store.deleteBook(isbn.c_str());
    store.saveBook(book);
    Transaction transaction{};
    transaction.type = 'I';
    std::strcpy(transaction.isbn, isbn.c_str());
    transaction.quantity = quantity;
    transaction.amountCents = totalCostCents;
    finance.appendTransaction(transaction);
    Operation operation{};
    std::strcpy(operation.userID, session.currentUser().c_str());
    std::strcpy(operation.type, "import");
    std::strcpy(operation.object, isbn.c_str());
    logger.appendOperation(operation);
    return true;
}
#include "Types.hpp"
#include "FileStore.hpp"
#include "Parser.hpp"
#include "Session.hpp"
#include "AccountManager.hpp"
#include "BookManager.hpp"
#include "FinanceManager.hpp"
#include "LogManager.hpp"

int main() {
    FileStore store;
    store.init();
    Session session;
    LogManager logger(store);
    FinanceManager finance(store);
    AccountManager account(store, session, logger);
    BookManager book(store, session, finance, logger);
    Parser parser;
    account.initRoot();

    return 0;
}
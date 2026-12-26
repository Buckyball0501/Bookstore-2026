#include "AccountManager.hpp"
#include <cstring>
AccountManager::AccountManager(FileStore& store, Session& session, LogManager& logger) : store(store), session(session), logger(logger) {}

void AccountManager::initRoot() {
    if (store.accountExists("root")) return;
    Account root{};
    std::strcpy(root.userID, "root");
    std::strcpy(root.password, "sjtu");
    root.privilege = PRIV_ROOT;
    std::strcpy(root.username, "root");
    store.saveAccount(root);
}

bool AccountManager::registerAccount(const char* userID, const char* password, const char* username) {
    if (store.accountExists(userID)) return false;
    Account newAccount{};
    std::strcpy(newAccount.userID, userID);
    std::strcpy(newAccount.password, password);
    newAccount.privilege = PRIV_CUSTOMER;
    std::strcpy(newAccount.username, username);
    store.saveAccount(newAccount);
    Operation operation{};
    std::strcpy(operation.userID, userID);
    std::strcpy(operation.type, "register");
    std::strcpy(operation.object, userID);
    logger.appendOperation(operation);
    return true;
}

bool AccountManager::su(const char* userID, const char* password, bool passwordProvided) {
    Account account{};
    if (!store.loadAccount(userID, account)) return false;
    int curPriv = session.currentPrivilege();
    if (curPriv <= account.privilege) {
        if (!passwordProvided) return false;
        if (std::strcmp(account.password, password) != 0) return false;
    } else {
        if (passwordProvided && std::strcmp(account.password, password) != 0) return false;
    }
    session.pushUser(userID, account.privilege);
    Operation operation{};
    std::strcpy(operation.userID, userID);
    std::strcpy(operation.type, "su");
    std::strcpy(operation.object, userID);
    logger.appendOperation(operation);
    return true;
}

bool AccountManager::logout() {
    if (!session.isLoggedIn()) return false;
    std::string user = session.currentUser();
    session.popUser();
    Operation operation{};
    std::strcpy(operation.userID, user.c_str());
    std::strcpy(operation.type, "logout");
    std::strcpy(operation.object, user.c_str());
    logger.appendOperation(operation);
    return true;
}

bool AccountManager::passwd(const char* userID, const char* currentPassword, const char* newPassword, bool currentProvided) {
    Account account{};
    if (!store.loadAccount(userID, account)) return false;
    int curPriv = session.currentPrivilege();
    if (curPriv != PRIV_ROOT) {
        if (!currentProvided) return false;
        if (std::strcmp(account.password, currentPassword) != 0) return false;
    } else {
        if (currentProvided && std::strcmp(account.password, currentPassword) != 0) return false;
    }
    std::strcpy(account.password, newPassword);
    store.deleteAccount(userID);
    store.saveAccount(account);
    Operation operation{};
    std::strcpy(operation.userID, session.currentUser().c_str());
    std::strcpy(operation.type, "passwd");
    std::strcpy(operation.object, userID);
    logger.appendOperation(operation);
    return true;
}

bool AccountManager::useradd(const char* userID, const char* password, int privilege, const char* username) {
    if (store.accountExists(userID)) return false;
    if (privilege >= session.currentPrivilege()) return false;
    Account newAccount{};
    std::strcpy(newAccount.userID, userID);
    std::strcpy(newAccount.password, password);
    newAccount.privilege = privilege;
    std::strcpy(newAccount.username, username);
    store.saveAccount(newAccount);
    Operation operation{};
    std::strcpy(operation.userID, userID);
    std::strcpy(operation.type, "register");
    std::strcpy(operation.object, userID);
    logger.appendOperation(operation);
    return true;
}

bool AccountManager::deleteUser(const char* userID) {
    if (!store.accountExists(userID)) return false;
    if (session.currentPrivilege() != PRIV_ROOT) return false;
    if (session.containsUser(userID)) return false;
    store.deleteAccount(userID);
    Operation operation{};
    std::strcpy(operation.userID, session.currentUser().c_str());
    std::strcpy(operation.type, "delete");
    std::strcpy(operation.object, userID);
    logger.appendOperation(operation);
    return true;
}

bool AccountManager::checkPrivilege(int requiredPrivilege) const {
    return session.currentPrivilege() >= requiredPrivilege;
}
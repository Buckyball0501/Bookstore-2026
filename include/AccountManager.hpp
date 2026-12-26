#ifndef ACCOUNTMANAGER_HPP
#define ACCOUNTMANAGER_HPP

#include "Types.hpp"
#include "FileStore.hpp"
#include "Session.hpp"
#include "LogManager.hpp"
#include <string>

class AccountManager {
private:
    FileStore& store;
    Session& session;
    LogManager& logger;

public:
    AccountManager(FileStore& store, Session& session, LogManager& logger);

    void initRoot();
    bool registerAccount(const char* userID, const char* password, const char* username);
    bool su(const char* userID, const char* password, bool passwordProvided);
    bool logout();
    bool passwd(const char* userID, const char* currentPassword, const char* newPassword, bool currentProvided);
    bool useradd(const char* userID, const char* password, int privilege, const char* username);
    bool deleteUser(const char* userID);
    bool checkPrivilege(int requiredPrivilege) const;
};

#endif // ACCOUNTMANAGER_HPP
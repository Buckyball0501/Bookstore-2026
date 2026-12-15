#ifndef ACCOUNTMANAGER_HPP
#define ACCOUNTMANAGER_HPP

#include "Types.hpp"
#include "FileStore.hpp"
#include "Session.hpp"
#include "LogManager.hpp"
#include <string>

class AccountManager {
public:
    AccountManager(FileStore& store, Session& session, LogManager& logger);

    void initRoot();
    bool registerAccount(const std::string& userID, const std::string& password, const std::string& username);
    bool su(const std::string& userID, const std::string& password, bool passwordProvided);
    bool logout();
    bool passwd(const std::string& userID, const std::string& currentPassword, const std::string& newPassword, bool currentProvided);
    bool useradd(const std::string& userID, const std::string& password, int privilege, const std::string& username);
    bool deleteUser(const std::string& userID);
    bool checkPrivilege(int requiredPrivilege) const;

private:
    FileStore& store;
    Session& session;
    LogManager& logger;
};

#endif // ACCOUNTMANAGER_HPP
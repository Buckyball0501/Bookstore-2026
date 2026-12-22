#ifndef LOGMANAGER_HPP
#define LOGMANAGER_HPP

#include "Types.hpp"
#include "FileStore.hpp"
#include <string>
#include <vector>

class LogManager {
private:
    FileStore& store;

public:
    explicit LogManager(FileStore& store);

    void appendOperation(const Operation& operation);
    std::vector<Operation> getOperations();
    void reportEmployee();
    void log();
};

#endif // LOGMANAGER_HPP
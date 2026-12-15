#ifndef LOGMANAGER_HPP
#define LOGMANAGER_HPP

#include "Types.hpp"
#include "FileStore.hpp"
#include <string>
#include <vector>

class LogManager {
public:
    explicit LogManager(FileStore& store);

    void appendOperation(const Operation& operation);
    std::vector<Operation> getOperations() const;
    void reportEmployee() const;
    void log() const;

private:
    FileStore& store;
};

#endif // LOGMANAGER_HPP
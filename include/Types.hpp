#ifndef TYPES_HPP
#define TYPES_HPP

#include <string>
#include <vector>
#include <cstdint>

struct Account {
    std::string userID;
    std::string password;
    int privilege;
    std::string username;
};

struct Book {
    std::string isbn;
    std::string name;
    std::string author;
    std::string keyword;
    long long priceCents;
    int stock;
};

struct Transaction {
    char type;
    std::string isbn;
    int quantity;
    long long amountCents;
    long long timestamp;
};

struct Operation {
    std::string userID;
    std::string type;
    std::string object;
    long long timestamp;
};

#endif // TYPES_HPP
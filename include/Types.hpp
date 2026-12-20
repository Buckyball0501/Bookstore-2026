#ifndef TYPES_HPP
#define TYPES_HPP

#include <iostream>

constexpr int PRIV_GUEST = 0;
constexpr int PRIV_CUSTOMER = 1;
constexpr int PRIV_STAFF = 3;
constexpr int PRIV_ROOT = 7;

struct Account {
    char userID[31];
    char password[31];
    int privilege;
    char username[31];
};

struct Book {
    char isbn[21];
    char name[61];
    char author[61];
    char keyword[61];
    long long priceCents;
    int stock;
};

struct Transaction {
    char type;
    char isbn[21];
    int quantity;
    long long amountCents;
    long long timestamp;
};

struct Operation {
    char userID[31];
    char type[31];
    char object[128];
    long long timestamp;
};

#endif // TYPES_HPP
#ifndef SESSION_HPP
#define SESSION_HPP

#include "Types.hpp"
#include <string>
#include <vector>
#include <unordered_map>

class Session {
private:
    struct StackEntry {
        std::string userID;
        int privilege;
        std::string selectedBook;
    };
    std::vector<StackEntry> loginStack;

public:
    Session();

    const std::string& currentUser() const;
    int currentPrivilege() const;
    const std::string& selectedBook() const;
    bool isLoggedIn() const;
    bool containsUser(const std::string& userID) const;

    void pushUser(const std::string& userID, int privilege);
    void popUser();
    void clear();

    void selectBook(const std::string& isbn);
    void clearSelectedBook();
    bool hasSelectedBook() const;

    void renameSelectedBook(const std::string& oldIsbn, const std::string& newIsbn);
};

#endif // SESSION_HPP

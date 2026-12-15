#ifndef SESSION_HPP
#define SESSION_HPP

#include "Types.hpp"
#include <string>
#include <vector>
#include <unordered_map>

class Session {
public:
    Session();

    const std::string& currentUser() const;
    int currentPrivilege() const;
    bool isLoggedIn() const;

    void pushUser(const std::string& userID);
    void popUser();
    void clear();

    void selectBook(const std::string& isbn);
    void clearSelectedBook();
    const std::string& selectedBook() const;
    bool hasSelectedBook() const;

private:
    std::vector<std::string> loginStack;
    std::unordered_map<std::string, std::string> selectedBooks;
};

#endif // SESSION_HPP

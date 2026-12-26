#include "Session.hpp"

Session::Session() {}

const std::string& Session::currentUser() const {
    static const std::string empty;
    if (loginStack.empty()) return empty;
    return loginStack.back().userID;
}
int Session::currentPrivilege() const {
    if (loginStack.empty()) return PRIV_GUEST;
    return loginStack.back().privilege;
}
const std::string& Session::selectedBook() const {
    static const std::string empty;
    if (loginStack.empty()) return empty;
    return loginStack.back().selectedBook;
}
bool Session::isLoggedIn() const {
    return !loginStack.empty();
}
bool Session::containsUser(const std::string& userID) const {
    for (const auto& entry : loginStack) {
        if (entry.userID == userID) return true;
    }
    return false;
}

void Session::pushUser(const std::string& userID, int privilege) {
    loginStack.push_back({userID, privilege, ""});
}
void Session::popUser() {
    if (!loginStack.empty()) loginStack.pop_back();
}
void Session::clear() {
    loginStack.clear();
}

void Session::selectBook(const std::string& isbn) {
    if (!loginStack.empty()) loginStack.back().selectedBook = isbn;
}
void Session::clearSelectedBook() {
    if (!loginStack.empty()) loginStack.back().selectedBook.clear();
}
bool Session::hasSelectedBook() const {
    if (loginStack.empty()) return false;
    return !loginStack.back().selectedBook.empty();
}

void Session::renameSelectedBook(const std::string& oldIsbn, const std::string& newIsbn) {
    for (auto& entry : loginStack) {
        if (entry.selectedBook == oldIsbn) {
            entry.selectedBook = newIsbn;
        }
    }
}
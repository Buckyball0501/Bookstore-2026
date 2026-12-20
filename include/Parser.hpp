#ifndef PARSER_HPP
#define PARSER_HPP

#include "Types.hpp"
#include <string>
#include <vector>

enum class CommandType {
    QUIT, EXIT, SU, LOGOUT,
    REGISTER, PASSWD, USERADD, DELETE_USER,
    SHOW_BOOK, BUY, SELECT, MODIFY, IMPORT,
    SHOW_FINANCE, REPORT_FINANCE, REPORT_EMPLOYEE,
    LOG, EMPTY, INVALID
};

struct ParsedCommand {
    CommandType type = CommandType::INVALID;
    std::vector<std::string> args;
};

class Parser {
public:
    ParsedCommand parse(const char* line) const;
    bool isValidUserId(const std::string& s) const;
    bool isValidPassword(const std::string& s) const;
    bool isValidUsername(const std::string& s) const;
    bool isValidPrivilege(const std::string& s) const;
    bool isValidIsbn(const std::string& s) const;
    bool isValidBookName(const std::string& s) const;
    bool isValidAuthor(const std::string& s) const;
    bool isValidKeyword(const std::string& s) const;
    bool isValidQuantity(const std::string& s) const;
    bool isValidPrice(const std::string& s) const;
};

#endif // PARSER_HPP
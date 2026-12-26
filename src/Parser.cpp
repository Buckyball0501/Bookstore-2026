#include "Parser.hpp"
#include <cstring>
#include <cctype>
#include <cstdlib>
#include <climits>
#include <algorithm>

namespace {

bool isIdChar(char c) {
    return std::isalnum(static_cast<unsigned char>(c)) || c == '_';
}

bool isASCIIVisible(unsigned char c) {
    return c >= 32 && c <= 126;
}

bool isLegalLine(const std::string& line) {
    for (unsigned char c : line) {
        if (!isASCIIVisible(c)) return false;
    }
    return true;
}

std::vector<std::string> splitTokens(const std::string& line) {
    std::vector<std::string> tokens;
    int i = 0, n = line.size();
    while (i < n) {
        while (i < n && line[i] == ' ') i++;
        if (i >= n) break;
        int j = i;
        while (j < n && line[j] != ' ') j++;
        tokens.push_back(line.substr(i, j - i));
        i = j;
    }
    return tokens;
}

bool parseOption(const std::string& token, std::string& key, std::string& value, bool& quoted) {
    quoted = false;
    if (token.size() < 3 || token[0] != '-') return false;
    auto eq = token.find('=');
    if (eq == std::string::npos || eq == 1) return false;
    key = token.substr(1, eq - 1);
    value = token.substr(eq + 1);
    if (value.size() >= 2 && value.front() == '"' && value.back() == '"') {
        quoted = true;
        value = value.substr(1, value.size() - 2);
    } else if (!value.empty() && (value.front() == '"' || value.back() == '"')) {
        return false;
    }

    return true;
}

}

ParsedCommand Parser::parse(const char* raw) const {
    ParsedCommand res;
    if (!raw) {
        res.type = CommandType::INVALID;
        return res;
    }
    std::string line(raw);
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (!isLegalLine(line)) {
        res.type = CommandType::INVALID;
        return res;
    }
    auto tokens = splitTokens(line);
    if (tokens.empty()) {
        res.type = CommandType::EMPTY;
        return res;
    }
    const std::string& cmd = tokens[0];
    res.args.assign(tokens.begin() + 1, tokens.end());
    if (cmd == "quit") {
        if (!res.args.empty()) {
            res.type = CommandType::INVALID;
            return res;
        }
        res.type = CommandType::QUIT;
    } else if (cmd == "exit") {
        if (!res.args.empty()) {
            res.type = CommandType::INVALID;
            return res;
        }
        res.type = CommandType::EXIT;
    } else if (cmd == "su") {
        if (res.args.size() < 1 || res.args.size() > 2) {
            res.type = CommandType::INVALID;
            return res;
        }
        if (!isValidUserId(res.args[0])) {
            res.type = CommandType::INVALID;
            return res;
        }
        if (res.args.size() == 2 && !isValidPassword(res.args[1])) {
            res.type = CommandType::INVALID;
            return res;
        }
        res.type = CommandType::SU;
    } else if (cmd == "logout") {
        if (!res.args.empty()) {
            res.type = CommandType::INVALID;
            return res;
        }
        res.type = CommandType::LOGOUT;
    } else if (cmd == "register") {
        if (res.args.size() != 3) {
            res.type = CommandType::INVALID;
            return res;
        }
        if (!isValidUserId(res.args[0]) || !isValidPassword(res.args[1]) || !isValidUsername(res.args[2])) {
            res.type = CommandType::INVALID;
            return res;
        }
        res.type = CommandType::REGISTER;
    } else if (cmd == "passwd") {
        if (res.args.size() < 2 || res.args.size() > 3) {
            res.type = CommandType::INVALID;
            return res;
        }
        if (!isValidUserId(res.args[0])) {
            res.type = CommandType::INVALID;
            return res;
        }
        if (res.args.size() == 3) {
            if (!isValidPassword(res.args[1]) || !isValidPassword(res.args[2])) {
                res.type = CommandType::INVALID;
                return res;
            }
        } else {
            if (!isValidPassword(res.args[1])) {
                res.type = CommandType::INVALID;
                return res;
            }
        }
        res.type = CommandType::PASSWD;
    } else if (cmd == "useradd") {
        if (res.args.size() != 4) {
            res.type = CommandType::INVALID;
            return res;
        }
        if (!isValidUserId(res.args[0]) || !isValidPassword(res.args[1]) || !isValidPrivilege(res.args[2]) || !isValidUsername(res.args[3])) {
            res.type = CommandType::INVALID;
            return res;
        }
        res.type = CommandType::USERADD;
    } else if (cmd == "delete") {
        if (res.args.size() != 1 || !isValidUserId(res.args[0])) {
            res.type = CommandType::INVALID;
            return res;
        }
        res.type = CommandType::DELETE_USER;
    } else if (cmd == "show") {
        if (res.args.empty()) {
            res.type = CommandType::SHOW_BOOK;
        } else if (res.args[0] == "finance") {
            if (res.args.size() > 2) {
                res.type = CommandType::INVALID;
                return res;
            }
            if (res.args.size() == 2) {
                if (!isValidQuantity(res.args[1])) {
                    res.type = CommandType::INVALID;
                    return res;
                }
                res.args = {res.args[1]};
            } else {
                res.args.clear();
            }
            res.type = CommandType::SHOW_FINANCE;
        } else {
            if (res.args.size() != 1) {
                res.type = CommandType::INVALID;
                return res;
            }
            std::string key, value;
            bool quoted = false;
            if (!parseOption(res.args[0], key, value, quoted)) {
                res.type = CommandType::INVALID;
                return res;
            }
            if (key != "ISBN" && key != "name" && key != "author" && key != "keyword") {
                res.type = CommandType::INVALID;
                return res;
            }
            if (value.empty()) { res.type = CommandType::INVALID; return res; }
            if (key == "ISBN" && (quoted || !isValidIsbn(value))) {
                res.type = CommandType::INVALID;
                return res;
            }
            if (key == "name" && (!quoted || !isValidBookName(value))) {
                res.type = CommandType::INVALID;
                return res;
            }
            if (key == "author" && (!quoted || !isValidAuthor(value))) {
                res.type = CommandType::INVALID;
                return res;
            }
            if (key == "keyword" && (!quoted || !isValidKeyword(value))) {
                res.type = CommandType::INVALID;
                return res;
            }
            res.args = {key, value};
            res.type = CommandType::SHOW_BOOK;
        }
    } else if (cmd == "buy") {
        if (res.args.size() != 2 || !isValidIsbn(res.args[0]) || !isValidQuantity(res.args[1])) {
            res.type = CommandType::INVALID;
            return res;
        }
        res.type = CommandType::BUY;
    } else if (cmd == "select") {
        if (res.args.size() != 1 || !isValidIsbn(res.args[0])) {
            res.type = CommandType::INVALID;
            return res;
        }
        res.type = CommandType::SELECT;
    } else if (cmd == "modify") {
        if (res.args.empty()) {
            res.type = CommandType::INVALID;
            return res;
        }
        bool seen[5] = {false, false, false, false, false};
        std::vector<std::string> parsed;
        for (const auto& tok : res.args) {
            std::string key, value;
            bool quoted = false;
            if (!parseOption(tok, key, value, quoted)) {
                res.type = CommandType::INVALID;
                return res;
            }
            int idx = -1;
            if (key == "ISBN") idx = 0;
            else if (key == "name") idx = 1;
            else if (key == "author") idx = 2;
            else if (key == "keyword") idx = 3;
            else if (key == "price") idx = 4;
            else {
                res.type = CommandType::INVALID;
                return res;
            }
            if (seen[idx]) {
                res.type = CommandType::INVALID;
                return res;
            }
            seen[idx] = true;
            if (value.empty()) {
                res.type = CommandType::INVALID;
                return res;
            }
            if (key == "ISBN" && (quoted || !isValidIsbn(value))) {
                res.type = CommandType::INVALID;
                return res;
            }
            if (key == "name" && (!quoted || !isValidBookName(value))) {
                res.type = CommandType::INVALID;
                return res;
            }
            if (key == "author" && (!quoted || !isValidAuthor(value))) {
                res.type = CommandType::INVALID;
                return res;
            }
            if (key == "keyword" && (!quoted || !isValidKeyword(value))) {
                res.type = CommandType::INVALID;
                return res;
            }
            if (key == "price" && (quoted || !isValidPrice(value))) {
                res.type = CommandType::INVALID;
                return res;
            }
            parsed.push_back(key);
            parsed.push_back(value);
        }
        res.args = parsed;
        res.type = CommandType::MODIFY;
    } else if (cmd == "import") {
        if (res.args.size() != 2 || !isValidQuantity(res.args[0]) || !isValidPrice(res.args[1])) {
            res.type = CommandType::INVALID;
            return res;
        }
        res.type = CommandType::IMPORT;
    } else if (cmd == "report") {
        if (res.args.size() != 1) {
            res.type = CommandType::INVALID;
            return res;
        }
        if (res.args[0] == "finance") res.type = CommandType::REPORT_FINANCE;
        else if (res.args[0] == "employee") res.type = CommandType::REPORT_EMPLOYEE;
        else res.type = CommandType::INVALID;
    } else if (cmd == "log") {
        if (!res.args.empty()) {
            res.type = CommandType::INVALID;
            return res;
        }
        res.type = CommandType::LOG;
    } else {
        res.type = CommandType::INVALID;
    }
    return res;
}

bool Parser::isValidUserId(const std::string& s) const {
    if (s.empty() || s.size() > 30) return false;
    for (unsigned char c : s) {
        if (!isIdChar((char)c)) return false;
    }
    return true;
}

bool Parser::isValidPassword(const std::string& s) const {
    return isValidUserId(s);
}

bool Parser::isValidUsername(const std::string& s) const {
    if (s.empty() || s.size() > 30) return false;
    for (unsigned char c : s) {
        if (!isASCIIVisible(c)) return false;
    }
    return true;
}

bool Parser::isValidPrivilege(const std::string& s) const {
    return s.size() == 1 && (s[0] == '1' || s[0] == '3' || s[0] == '7');
}

bool Parser::isValidIsbn(const std::string& s) const {
    if (s.empty() || s.size() > 20) return false;
    for (unsigned char c : s) if (!isASCIIVisible(c)) return false;
    return true;
}

bool Parser::isValidBookName(const std::string& s) const {
    if (s.empty() || s.size() > 60) return false;
    for (unsigned char c : s) {
        if (!isASCIIVisible(c) || c == '"') return false;
    }
    return true;
}

bool Parser::isValidAuthor(const std::string& s) const {
    return isValidBookName(s);
}

bool Parser::isValidKeyword(const std::string& s) const {
    if (s.empty() || s.size() > 60) return false;
    for (unsigned char c : s) {
        if (!isASCIIVisible(c) || c == '"') return false;
    }
    if (s.front() == '|' || s.back() == '|') return false;
    std::vector<std::string> parts;
    std::string cur;
    for (char ch : s) {
        if (ch == '|') {
            if (cur.empty()) return false;
            parts.push_back(cur);
            cur.clear();
        } else {
            cur.push_back(ch);
        }
    }
    if (cur.empty()) return false;
    parts.push_back(cur);
    std::sort(parts.begin(), parts.end());
    for (int i = 1; i < parts.size(); i++) {
        if (parts[i] == parts[i - 1]) return false;
    }
    return true;
}

bool Parser::isValidQuantity(const std::string& s) const {
    if (s.empty() || s.size() > 10) return false;
    for (unsigned char c : s) {
        if (!std::isdigit(c)) return false;
    }
    long long v = std::atoll(s.c_str());
    return v <= INT_MAX;
}

bool Parser::isValidPrice(const std::string& s) const {
    if (s.empty() || s.size() > 13) return false;
    int dotPos = -1;
    for (int i = 0; i < s.size(); i++) {
        unsigned char c = s[i];
        if (c == '.') {
            if (dotPos != -1) return false;
            dotPos = i;
        } else if (!std::isdigit(c)) {
            return false;
        }
    }
    if (dotPos == -1) return true;
    if (dotPos == 0) return false;
    if (dotPos == s.size() - 1) return false;
    int frac = s.size() - dotPos - 1;
    return frac == 1 || frac == 2;
}
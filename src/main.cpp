#include "Types.hpp"
#include "FileStore.hpp"
#include "Parser.hpp"
#include "Session.hpp"
#include "AccountManager.hpp"
#include "BookManager.hpp"
#include "FinanceManager.hpp"
#include "LogManager.hpp"
#include <iostream>
#include <string>
#include <iomanip>

int main() {
    FileStore store;
    store.init();
    Session session;
    LogManager logger(store);
    FinanceManager finance(store);
    AccountManager account(store, session, logger);
    BookManager book(store, session, finance, logger);
    Parser parser;
    account.initRoot();
    std::string command;
    while (std::getline(std::cin, command)) {
        ParsedCommand cmd = parser.parse(command.c_str());
        if (cmd.type == CommandType::EMPTY) continue;
        if (cmd.type == CommandType::INVALID) {
            std::cout << "Invalid\n";
            continue;
        }
        if (cmd.type == CommandType::QUIT || cmd.type == CommandType::EXIT) {
            session.clear();
            break;
        }
        int need = 0;
        switch (cmd.type) {
            case CommandType::LOGOUT:
            case CommandType::PASSWD:
            case CommandType::SHOW_BOOK:
            case CommandType::BUY:
                need = PRIV_CUSTOMER;
                break;
            case CommandType::USERADD:
            case CommandType::SELECT:
            case CommandType::MODIFY:
            case CommandType::IMPORT:
                need = PRIV_STAFF;
                break;
            case CommandType::DELETE_USER:
            case CommandType::SHOW_FINANCE:
            case CommandType::REPORT_FINANCE:
            case CommandType::REPORT_EMPLOYEE:
            case CommandType::LOG:
                need = PRIV_ROOT;
                break;
            default:
                need = PRIV_GUEST;
                break;
        }
        if (session.currentPrivilege() < need) {
            std::cout << "Invalid\n";
            continue;
        }
        switch (cmd.type) {
            case CommandType::SU: {
                bool flag = false;
                const char* password = "";
                if (cmd.args.size() == 2) {
                    flag = true;
                    password = cmd.args[1].c_str();
                }
                if (!account.su(cmd.args[0].c_str(), password, flag)) {
                    std::cout << "Invalid\n";
                }
                break;
            }
            case CommandType::LOGOUT: {
                if (!account.logout()) {
                    std::cout << "Invalid\n";
                }
                break;
            }
            case CommandType::REGISTER: {
                if (!account.registerAccount(cmd.args[0].c_str(), cmd.args[1].c_str(), cmd.args[2].c_str())) {
                    std::cout << "Invalid\n";
                }
                break;
            }
            case CommandType::PASSWD: {
                if (cmd.args.size() == 3) {
                    if (!account.passwd(cmd.args[0].c_str(), cmd.args[1].c_str(), cmd.args[2].c_str(), true)) {
                        std::cout << "Invalid\n";
                    }
                } else {
                    if (!account.passwd(cmd.args[0].c_str(), "", cmd.args[1].c_str(), false)) {
                        std::cout << "Invalid\n";
                    }
                }
                break;
            }
            case CommandType::USERADD: {
                if (!account.useradd(cmd.args[0].c_str(), cmd.args[1].c_str(), std::stoi(cmd.args[2]), cmd.args[3].c_str())) {
                    std::cout << "Invalid\n";
                }
                break;
            }
            case CommandType::DELETE_USER: {
                if (!account.deleteUser(cmd.args[0].c_str())) {
                    std::cout << "Invalid\n";
                }
                break;
            }
            case CommandType::SHOW_BOOK: {
                const char* field = cmd.args.empty() ? nullptr : cmd.args[0].c_str();
                const char* value = cmd.args.empty() ? nullptr : cmd.args[1].c_str();
                auto books = book.showBooks(field, value);
                if (books.empty()) {
                    std::cout << "\n";
                } else {
                    for (const auto& b : books) {
                        std::cout << b.isbn << "\t" << b.name << "\t"  << b.author << "\t"
                                  << b.keyword << "\t" << std::fixed << std::setprecision(2)
                                  << b.priceCents / 100.0 << "\t" << b.stock << "\n";
                    }
                }
                break;
            }
            case CommandType::BUY: {
                long long total = book.buy(cmd.args[0].c_str(), std::stoi(cmd.args[1]));
                if (total < 0) {
                    std::cout << "Invalid\n";
                } else {
                    std::cout << std::fixed << std::setprecision(2) << total / 100.0 << "\n";
                }
                break;
            }
            case CommandType::SELECT: {
                if (!book.select(cmd.args[0].c_str())) {
                    std::cout << "Invalid\n";
                }
                break;
            }
            case CommandType::MODIFY: {
                if (!book.modify(cmd.args)) {
                    std::cout << "Invalid\n";
                }
                break;
            }
            case CommandType::IMPORT: {
                if (!book.import(std::stoi(cmd.args[0]), cmd.args[1].c_str())) {
                    std::cout << "Invalid\n";
                }
                break;
            }
            case CommandType::SHOW_FINANCE: {
                int count = 0;
                bool hasCount = false;
                if (!cmd.args.empty()) {
                    count = std::stoi(cmd.args[0]);
                    hasCount = true;
                }
                finance.showFinance(count, hasCount);
                break;
            }
            case CommandType::REPORT_FINANCE: {
                if (!account.checkPrivilege(PRIV_ROOT)) {
                    std::cout << "Invalid\n";
                    break;
                }
                finance.reportFinance();
                break;
            }
            case CommandType::REPORT_EMPLOYEE: {
                if (!account.checkPrivilege(PRIV_ROOT)) {
                    std::cout << "Invalid\n";
                    break;
                }
                logger.reportEmployee();
                break;
            }
            case CommandType::LOG: {
                if (!account.checkPrivilege(PRIV_ROOT)) {
                    std::cout << "Invalid\n";
                    break;
                }
                logger.log();
                break;
            }
            default:
                std::cout << "Invalid\n";
                break;
        }
    }
    return 0;
}
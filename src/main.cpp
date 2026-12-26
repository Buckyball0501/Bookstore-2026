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
                if (!book.buy(cmd.args[0].c_str(), std::stoi(cmd.args[1]))) {
                    std::cout << "Invalid\n";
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
                long long totalCostCents = static_cast<long long>(std::stod(cmd.args[1]) * 100);
                if (!book.import(std::stoi(cmd.args[0]), totalCostCents)) {
                    std::cout << "Invalid\n";
                }
                break;
            }
            case CommandType::SHOW_FINANCE: {
                int count = cmd.args.empty() ? 0 : std::stoi(cmd.args[0]);
                finance.showFinance(count, !cmd.args.empty());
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
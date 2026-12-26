cmake_minimum_required(VERSION 3.10)
project(BasicInterpreter)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 添加调试标志
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g")

# 包含目录
include_directories(include)

# 源文件
set(SOURCES
    src/main.cpp
    src/Parser.cpp
    src/Session.cpp
    src/AccountManager.cpp
    src/BookManager.cpp
    src/FinanceManager.cpp
    src/LogManager.cpp
    src/FileStore.cpp
)

# 创建可执行文件
add_executable(code ${SOURCES})

# 创建附着式测试程序
add_executable(attached_test AttachedTest.cpp)

# 创建Scope测试程序
add_executable(scope_test ScopeTest.cpp)
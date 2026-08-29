cmake_minimum_required(VERSION 3.16)
project(ATMSimulatorQt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt5 REQUIRED COMPONENTS Widgets Sql)

add_executable(atm_simulator
    src/main.cpp
    src/Conn.cpp
    src/Login.cpp
    src/Signup.cpp
    src/Signup2.cpp
    src/Signup3.cpp
    src/AtmMenu.cpp
    src/Deposit.cpp
    src/Withdrawl.cpp
    src/BalanceEnquiry.cpp
    src/MiniStatement.cpp
    src/FastCash.cpp
    src/Pin.cpp
)

target_link_libraries(atm_simulator PRIVATE Qt5::Widgets Qt5::Sql)

# 🏧 ATM Simulator System

A desktop-based **ATM Simulator** built using **C++17, Qt5, and SQLite**. The project provides a graphical interface that simulates common ATM operations such as account creation, login, deposits, withdrawals, balance enquiry, mini statements, fast cash, and PIN management.

The project is a **C++/Qt port of an ATM Simulator originally implemented using Java Swing**, with Qt Widgets used for the graphical interface and SQLite used instead of MySQL for database storage.

---

## ✨ Features

* 🔐 User login using card number and PIN
* 📝 Multi-step account registration
* 💰 Cash deposit
* 💸 Cash withdrawal
* 💳 Fast cash
* 💵 Balance enquiry
* 📄 Mini statement
* 🔑 PIN change
* 🗄️ Persistent local database using SQLite
* 🖥️ Desktop GUI using Qt Widgets
* 🧩 Modular C++ source structure

---

## 🛠️ Tech Stack

| Technology     | Purpose                   |
| -------------- | ------------------------- |
| **C++17**      | Application logic         |
| **Qt5**        | Graphical User Interface  |
| **Qt Widgets** | UI components and screens |
| **Qt SQL**     | Database interaction      |
| **SQLite**     | Local database            |
| **CMake**      | Build system              |
| **Ninja**      | Build backend             |

---

## 📂 Project Structure

```text
atm-cpp-qt/
│
├── CMakeLists.txt
├── README.md
├── schema.sql
│
├── src/
│   ├── main.cpp
│   │
│   ├── Conn.cpp
│   ├── Conn.h
│   │
│   ├── Login.cpp
│   ├── Login.h
│   │
│   ├── Signup.cpp
│   ├── Signup.h
│   ├── Signup2.cpp
│   ├── Signup2.h
│   ├── Signup3.cpp
│   ├── Signup3.h
│   │
│   ├── AtmMenu.cpp
│   ├── AtmMenu.h
│   │
│   ├── Deposit.cpp
│   ├── Deposit.h
│   ├── Withdrawl.cpp
│   ├── Withdrawl.h
│   ├── BalanceEnquiry.cpp
│   ├── BalanceEnquiry.h
│   ├── MiniStatement.cpp
│   ├── MiniStatement.h
│   ├── FastCash.cpp
│   ├── FastCash.h
│   ├── Pin.cpp
│   ├── Pin.h
│   │
│   └── Utils.h
│
└── build/
```

---

## 🏗️ Application Architecture

The application follows a modular GUI-based architecture:

```text
                    ┌─────────────────┐
                    │    main.cpp     │
                    │ Application     │
                    │ Entry Point     │
                    └────────┬────────┘
                             │
                             ▼
                    ┌─────────────────┐
                    │      Login      │
                    └────────┬────────┘
                             │
                    Successful Login
                             │
                             ▼
                    ┌─────────────────┐
                    │     ATM Menu    │
                    └────────┬────────┘
                             │
          ┌──────────────────┼──────────────────┐
          │                  │                  │
          ▼                  ▼                  ▼
      Deposit            Withdraw          Balance
          │                  │              Enquiry
          │                  │                  │
          └──────────────────┼──────────────────┘
                             │
                             ▼
                       Mini Statement
                             │
                             ▼
                     Fast Cash / PIN
                             │
                             ▼
                    ┌─────────────────┐
                    │    Qt SQL       │
                    └────────┬────────┘
                             │
                             ▼
                    ┌─────────────────┐
                    │     SQLite      │
                    │ Database        │
                    └─────────────────┘
```

---

## 🗃️ Database

The project uses **SQLite** for local data storage.

On the first launch, the application creates:

```text
bankmanagementsystem.db
```

The database follows the same five-table structure as the original project:

```text
signup
signup2
signup3
login
bank
```

The application creates and manages the database locally, so **no external database server is required**.

The repository also contains `schema.sql`, which provides the equivalent SQL schema.

---

## ⚙️ Prerequisites

Before building the project, install:

* **CMake 3.16 or newer**
* **C++17-compatible compiler**
* **Qt5**

  * Qt Widgets
  * Qt SQL
  * SQLite driver/plugin

### Windows

The project can be built using **MSYS2 UCRT64**, MinGW/G++, Qt5 and CMake.

Example environment:

```text
MSYS2 UCRT64
G++ 16.x
Qt 5.15.x
CMake 4.x
```

---

## 🚀 Build Instructions

### 1. Clone the repository

```bash
git clone <YOUR_REPOSITORY_URL>
```

Navigate into the project:

```bash
cd atm-cpp-qt
```

---

### 2. Create a build directory

```bash
mkdir build
cd build
```

---

### 3. Configure the project

```bash
cmake ..
```

CMake will detect the C++ compiler and Qt5 installation and generate the build files.

---

### 4. Build the application

```bash
cmake --build .
```

If the build succeeds, the executable will be generated in the build directory.

---

## ▶️ Running the Application

### Windows

From the `build` directory:

```bash
./atm_simulator.exe
```

### Linux/macOS

```bash
./atm_simulator
```

---

## 🧪 Using the Application

On the first launch:

1. Open the application.
2. Select **New Account / Signup**.
3. Complete the registration process.
4. Note the generated card number and PIN.
5. Return to the login screen.
6. Log in using the generated credentials.
7. Use the ATM menu to test the available operations.

---

## 🔄 ATM Workflow

```text
Start Application
       │
       ▼
     Login
       │
       ├──────── Invalid ────────► Error Message
       │
       ▼
  Successful Login
       │
       ▼
    ATM Menu
       │
       ├──► Deposit
       │
       ├──► Withdraw
       │
       ├──► Balance Enquiry
       │
       ├──► Mini Statement
       │
       ├──► Fast Cash
       │
       └──► PIN Change
```

---

## 📌 Module Description

### `main.cpp`

Entry point of the C++ application. Initializes the Qt application and starts the GUI.

### `Conn.cpp / Conn.h`

Handles database connectivity using Qt SQL.

### `Login.cpp / Login.h`

Handles user authentication using card number and PIN.

### `Signup.cpp / Signup.h`

First page of the account registration process.

### `Signup2.cpp / Signup2.h`

Second page of account registration.

### `Signup3.cpp / Signup3.h`

Final page of account registration and account-related information.

### `AtmMenu.cpp / AtmMenu.h`

Displays the main ATM operations after successful login.

### `Deposit.cpp / Deposit.h`

Handles deposit transactions.

### `Withdrawl.cpp / Withdrawl.h`

Handles withdrawal transactions.

### `BalanceEnquiry.cpp / BalanceEnquiry.h`

Retrieves and displays the current account balance.

### `MiniStatement.cpp / MiniStatement.h`

Displays transaction information for the account.

### `FastCash.cpp / FastCash.h`

Provides predefined withdrawal amounts for faster transactions.

### `Pin.cpp / Pin.h`

Handles PIN-related operations.

### `Utils.h`

Contains shared helpers used for balance and transaction-related operations.

---

## 🔐 Database & Security

The project uses **Qt's parameterized `QSqlQuery`** for database operations.

Parameterized queries use placeholders rather than directly concatenating user input into SQL statements. This helps protect database operations against SQL injection.

---

## 🎯 Project Objectives

The project demonstrates:

* Object-oriented programming using C++
* GUI development using Qt
* Database integration using Qt SQL
* SQLite database management
* Modular software design
* Event-driven programming
* CMake-based C++ project configuration
* Basic financial transaction workflows

---

## 🔮 Possible Future Improvements

Potential improvements include:

* Transaction rollback and stronger transaction handling
* Improved input validation
* Account lockout after repeated failed PIN attempts
* Admin dashboard
* ATM cash inventory management
* Receipt generation
* Transaction export
* Improved UI/UX
* Unit and integration testing
* Encryption of sensitive information
* Better database constraints and validation

---

## 👩‍💻 Author

**Janhavi Deshpande**

C++ | Qt | SQLite | CMake

---

## 📄 License

This project is intended for educational and demonstration purposes.

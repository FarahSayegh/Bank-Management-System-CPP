# Bank Management System

A console-based **Bank Management System** developed in C++ that allows users to manage clients, perform banking transactions, and administer system users. The project uses text files for data storage and includes login authentication and permission-based access control.

## Features

### 1. Client Management
- Show all clients.
- Add new clients.
- Delete existing clients.
- Update client information.
- Find clients by account number.

### 2. Transactions
- Deposit money into client accounts.
- Withdraw money from client accounts.
- Display the total balances of all clients.

### 3. User Management
- List all system users.
- Add new users.
- Delete existing users.
- Update user information.
- Find users by username.
- Prevent deletion of the default Admin account.

### 4. Login & Permissions
- Login screen with username and password authentication.
- Permission-based access to system features.
- Assign specific permissions to users.
- Grant full access to selected users.
- Control access to client management, transactions, and user management.

## Technologies & Libraries
- **Language:** C++
- **Libraries:**
  - `iostream` – Input and output operations.
  - `iomanip` – Formatted output.
  - `fstream` – File handling and data storage.
  - `string` – String manipulation.
  - `vector` – Dynamic data storage.

## Data Storage

The system stores information in two text files:

**1. Clients.txt**

Stores client information:
- Account Number
- PIN Code
- Client Name
- Phone Number
- Account Balance

**2. Users.txt**

Stores system user information:
- Username
- Password
- Permissions

Records are stored using the custom delimiter `#//#`.

## How to Run

### Requirements
- A C++ compiler (e.g., GCC or MinGW).
- A terminal or command prompt.

### Compilation
```bash
g++ main.cpp -o BankManagement
```

### Execution
On Windows:
```bash
BankManagement.exe
```

**Note:** The program uses Windows-specific commands such as `system("cls")` and `system("pause")`. These may need to be adapted for Linux or macOS.

## Main Menu

After successfully logging in, users can access the options permitted by their assigned permissions:

1. Show Client List
2. Add New Client
3. Delete Client
4. Update Client Info
5. Find Client
6. Transactions
7. Manage Users
8. Logout

### Transactions Menu
1. Deposit
2. Withdraw
3. Total Balances
4. Main Menu

### User Management Menu
1. List Users
2. Add New User
3. Delete User
4. Update User
5. Find User
6. Main Menu

## Project Structure

```text
Bank-Management-System-CPP/
│
├── main.cpp
├── Clients.txt
├── Users.txt
└── README.md
```

## Learning Objectives

This project was developed to practice and improve skills in:
- C++ programming fundamentals.
- Using structs, enums, and functions.
- Modular programming and code organization.
- Working with vectors and data manipulation.
- File handling using `fstream`.
- Reading and writing data in text files.
- Implementing CRUD operations (Create, Read, Update, Delete).
- Building menu-driven console applications.
- Implementing login authentication.
- Managing user permissions and access control.

## Future Improvements

- Improve input validation and error handling.
- Implement PIN-based client authentication.
- Prevent negative or invalid transaction amounts.
- Add transaction history and logs.
- Encrypt sensitive information and securely store passwords.
- Replace text-file storage with a database.
- Develop a graphical user interface (GUI).

## Disclaimer

This project is intended for educational purposes only. User passwords and client PINs are stored in plain text, so the system should not be used with real financial information or credentials.

---

**Language:** C++  
**Project Type:** Console Application

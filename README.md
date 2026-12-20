# Bank Management System (C++)

A console-based Bank Management System developed using C++. The application allows users to manage bank client records and perform basic financial transactions through a menu-driven interface.

The project uses file handling to store and retrieve client information, allowing data to persist between program executions.

## Features

### Client Management
- **Show Client List:** Display all registered clients and their account information.
- **Add New Client:** Register new clients with unique account numbers.
- **Delete Client:** Remove existing client records after confirmation.
- **Update Client Information:** Modify client details, including PIN, name, phone number, and account balance.
- **Find Client:** Search for a client using their account number.

### Transactions
- **Deposit:** Add money to an existing client's account.
- **Withdraw:** Withdraw money from an account, with a balance check.
- **Total Balances:** Display all clients' balances and calculate the combined balance of all accounts.

## Technologies Used

- **Programming Language:** C++
- **Standard Libraries:**
  - `iostream` – Input and output operations.
  - `iomanip` – Formatting console output.
  - `fstream` – File handling and data persistence.
  - `string` – String manipulation.
  - `vector` – Managing collections of client records.

## Data Storage

Client information is stored in a text file named `Clients.txt`.

Each client record contains:

- Account Number
- PIN Code
- Client Name
- Phone Number
- Account Balance

Records are stored using a custom delimiter (`#//#`) to separate individual fields.

The application reads client records from the file when needed and updates the file when client information or account balances change.

## Getting Started

### Prerequisites

- A C++ compiler (such as GCC or MinGW).
- A C++ development environment or code editor.

### Compilation

Compile the source code using:

```bash
g++ main.cpp -o BankManagement
```

### Run

On Windows:

```bash
BankManagement.exe
```

On Linux/macOS, compilation and execution may require adapting the Windows-specific console commands (`system("cls")` and `system("pause")`).

## Project Structure

```text
Bank-Management-System-CPP/
│
├── main.cpp
├── Clients.txt
└── README.md
```

`Clients.txt` is created and populated by the application when client records are added.

## Application Menu

### Main Menu

1. Show Client List
2. Add New Client
3. Delete Client
4. Update Client Info
5. Find Client
6. Transactions
7. Exit

### Transactions Menu

1. Deposit
2. Withdraw
3. Total Balances
4. Back to Main Menu

## Learning Objectives

This project demonstrates practical applications of fundamental C++ programming concepts, including:

- Structures (`struct`) and enumerations (`enum`).
- Functions and modular programming.
- Vectors and data manipulation.
- File handling using `fstream`.
- Reading, writing, and updating text files.
- Searching and managing records.
- Implementing menu-driven console applications.

## Future Improvements

- Add input validation and error handling.
- Implement PIN-based authentication.
- Prevent negative deposits and invalid withdrawal amounts.
- Add transaction history.
- Improve data security by encrypting sensitive information.
- Replace text-file storage with a database.
- Introduce a graphical user interface (GUI).

## Disclaimer

This project is developed for educational purposes. It is not intended for real-world banking operations. Sensitive information such as PIN codes is currently stored in plain text.

---

**Language:** C++  
**Project Type:** Console Application

# Banking-And-ATM-System-using-C
# Banking and ATM Transaction Management System

## Project Overview

The **Banking and ATM Transaction Management System** is a menu-driven application developed using the C programming language. It simulates basic banking operations and ATM services, allowing users to manage their bank accounts through a simple console interface.

The system uses structures, functions, pointers, and file handling to store account information and maintain transaction records.

## Features

- **Create Account:** Register a new bank account with an account number, PIN, and initial deposit.
- **ATM Login:** Access banking services using an account number and PIN.
- **Check Balance:** View the current account balance.
- **Deposit Money:** Add money to the bank account.
- **Withdraw Money:** Withdraw money if sufficient balance is available.
- **Change PIN:** Update the existing ATM PIN.
- **Mini Statement:** View previous deposit and withdrawal transactions.
- **Logout:** Securely exit the ATM menu.

## Technologies Used

- Programming Language: C
- Compiler: GCC
- IDE: VS Code / Code::Blocks
- File Handling: Binary and Text Files

## C Concepts Implemented

| Concept | Purpose |
|---|---|
| Structures | Store account details |
| Functions | Organize program operations |
| Pointers | Modify account information |
| File Handling | Store account and transaction records |
| `fread()` | Read account records |
| `fwrite()` | Write account records |
| `fseek()` | Update existing records |
| Loops | Repeat menu operations |
| Switch Case | Handle user choices |
| Time Functions | Record transaction timestamps |

## Project Structure

```text
Banking-ATM-Management-System/
│
├── banking.c
├── accounts.dat
├── transactions.txt
└── README.md
```

**Note:** `accounts.dat` and `transactions.txt` are generated automatically when the application runs and performs relevant operations.

## How to Run the Project

### Step 1: Clone the Repository

```bash
git clone https://github.com/your-username/Banking-ATM-Management-System.git
```

### Step 2: Open the Project Folder

```bash
cd Banking-ATM-Management-System
```

### Step 3: Compile the Program

```bash
gcc banking.c -o banking
```

### Step 4: Run the Application

**Windows:**
```bash
banking.exe
```

**Linux / macOS:**
```bash
./banking
```

## Sample Output

```text
====================================
 BANKING AND ATM MANAGEMENT SYSTEM
====================================
1. Create New Account
2. Login to ATM
3. Exit
====================================

Enter your choice: 1

Enter Account Number: 1001
Set your ATM PIN: 1234
Enter Initial Deposit: 5000

Account Created Successfully!
Your Account Number: 1001
```

## Learning Outcomes

Through this project, I learned:

- How to develop a menu-driven application using C.
- How to implement structures and user-defined functions.
- How to use pointers to modify structure members.
- How to store and retrieve information using file handling.
- How to implement basic banking operations.
- How to maintain transaction history using text files.

## Future Enhancements

- Add customer name and personal details.
- Implement stronger PIN security and password protection.
- Add fund transfer between accounts.
- Generate downloadable transaction statements.
- Develop a graphical user interface.
- Implement database integration.

## Author

**Dipak Yadav**

C Programming Project – Banking and ATM Transaction Management System

## Disclaimer

This project is developed for educational purposes to demonstrate C programming concepts. It is a basic banking simulation and is not intended for real-world financial transactions.

# 🏦 Persistent Banking Management System

A C++17 banking application that simulates real-world banking operations using Object-Oriented Programming, file persistence, authentication, and exception handling.

---

## ✨ Features

- 🔐 PIN-based Authentication
- 💰 Savings, Checking, and Premium Accounts
- 💵 Deposit and Withdrawal Operations
- 🔄 Inter-account Fund Transfers
- 🧾 Timestamped Transaction History
- 💾 File-based Persistence (data survives restarts)
- 📈 Interest Calculation and Monthly Fees
- 📊 Bank Analytics Dashboard
- ⚠️ Exception-driven Validation and Error Handling
- 🔑 PIN Change Support

---

## 🛠 Technologies Used

- C++17
- Object-Oriented Programming (OOP)
- STL (`vector`, `unique_ptr`)
- File Handling
- Exception Handling
- Polymorphism and Inheritance

---

## 📂 Project Structure

```text
BankManagementSystem/
│
├── bank.h
├── bank.cpp
├── main.cpp
├── bank_data.txt
├── README.md
└── .gitignore
```

---

## 🚀 Build and Run

Compile:

```bash
g++ -std=c++17 main.cpp bank.cpp -o bank
```

Run:

### Windows

```bash
bank.exe
```

### Linux / macOS

```bash
./bank
```

---

## 👤 Demo Accounts

| Account Type | Account Number | PIN |
|-------------|----------------|------|
| Savings | S101 | 1234 |
| Checking | C202 | 5678 |
| Premium | P303 | 9999 |

---

## 📸 Sample Functionalities

- Create new accounts
- Login using account number and PIN
- Deposit and withdraw funds
- Calculate monthly interest
- Apply monthly fees
- Transfer money between accounts
- Display account statements
- Save and reload account data automatically

---

## 🔮 Future Improvements

- Export account statements to text files
- Account locking after multiple failed login attempts
- Unit testing
- Multi-threaded monthly processing

---

## 📌 Resume Highlights

- Designed a persistent banking system using abstract classes, inheritance, and runtime polymorphism.
- Implemented secure authentication, transaction tracking, and file-based serialization.
- Utilized STL containers and smart pointers to ensure memory-safe operations.
- Integrated exception handling for robust validation and error management.

---

## 👨‍💻 Author

**Sahil kumar Singh**

If you found this project useful, feel free to ⭐ the repository.
# 🏦 Bank Management System — Bank 2 (With Transactions)

A console-based **Bank Management System** built using **C++** as part of my learning journey in **Programming and Problem Solving**.

This version expands upon **Bank 1** by adding a complete **Transactions module** alongside client record management, practicing file handling, data organization, and modular design in C++.


## ✨ Features

### 👥 Client Management (CRUD)
- 📋 **Show Client List:** Display all clients in a formatted table.
- ➕ **Add New Client:** Add new clients while preventing duplicate account numbers.
- 🔍 **Find Client:** Search for a client using their account number.
- ✏️ **Update Client Info:** Modify existing client information.
- 🗑️ **Delete Client:** Delete a client after confirmation.
- 💾 **Data Persistence:** Save and retrieve client records using text files.

### 💰 Transactions
- 💵 **Deposit:** Deposit money into a client's account and update the balance in the file.
- 💸 **Withdraw:** Withdraw money with balance validation (preventing withdrawals exceeding the current balance).
- 📊 **Total Balances:** Display all clients' balances in a clean table along with the total sum of all balances.


## 🛠️ Technologies & Concepts
- **C++**
- **File Handling:** Using `fstream` to read, append, and overwrite data.
- **Structs:** Organizing client information (`sClient`).
- **Vectors:** Managing collections of client records.
- **Enums:** Defining main menu options (`enMainMenuOptions`) and transactions menu options (`enTransactionsMenuOptions`).
- **String Parsing & Splitting:** Extracting and formatting client data using custom delimiters (`#//#`).
- **Functions:** Organizing code into smaller, reusable parts and screens.


## 📂 Project Structure

```
Bank-Management-System-CPP/
├── Project1-Bank.cpp          # Version 1: Client Management (CRUD)
├── Project2-Bank.cpp          # Version 2: Full System with Transactions
├── Client.txt                 # Data storage file
└── README.md
```
## 🚀 How to Run
 1. **Clone the repository:**
git clone https://github.com/Al-Zahraa17/Bank-Management-System-CPP.git

 2. **Navigate to the project directory:**
cd Bank-Management-System-CPP
   
 3. **Compile the source code (Version 2):**
g++ Project2-Bank.cpp -o BankSystem
   
 4. **Run the program:**
   * **On Windows:**
.\BankSystem.exe
     
   * **On macOS / Linux:**
./BankSystem

## 📚 What I Learned
Through this project, I practiced:
 * Working with files and persistent data storage.
 * Implementing CRUD operations (Create, Read, Update, Delete).
 * Building financial transaction logic with input and balance validation.
 * Organizing data using struct, vector, and enum.
 * Converting between strings and structured records.
 * Breaking a program into smaller, well-structured functions.
 * Improving problem-solving and code organization skills.
## 🎯 Project Context
This project was developed as a practical application during **Course 7 — Programming & Problem Solving** on **Programming Advices** (guided by **Dr. Mohammed Abu-Hadhoud**). It represents another step in my journey of learning C++ and building practical programming projects.
## 👩🏻‍💻 Author
**Al-Zahraa** — Created as part of my programming learning journey.

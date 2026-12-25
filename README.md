# CodeAlpha_BankingSystem

A menu-driven Bank Management System built in C using **structures**, **functions**, and **file handling** (`account.txt`) for **Task 4** of the **CodeAlpha C Programming Internship**.

## Features
- **Create Account** (account number, holder name, and initial deposit)
- **Deposit Money** with automatic balance updates
- **Withdraw Money** with insufficient-balance validation
- **Display Account Details** (formatted account summary)
- **Persistent Storage** using a plain text file (`account.txt`) so account data is saved across runs

## Files
- `BANK.c` — Source code for the Banking System
- `account.txt` — Automatically created text file that stores the account details

## How to Run
1. Compile the program:
   ```bash
   gcc BANK.c -o BANK

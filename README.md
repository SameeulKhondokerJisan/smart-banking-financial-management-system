# Smart Banking & Financial Transaction Management System

[![CI](https://github.com/SameeulKhondokerJisan/smart-banking-financial-management-system/actions/workflows/ci.yml/badge.svg)](https://github.com/SameeulKhondokerJisan/smart-banking-financial-management-system/actions/workflows/ci.yml)

## Overview
The Smart Banking & Financial Transaction Management System is a console-based banking application written in C. The system simulates core banking operations including account creation, deposits, withdrawals, loan processing, and financial analytics.

The system also includes authentication, logging, and file-based storage to maintain banking records and transactions.

## Features

### Authentication System
- Admin login with username and password
- Passwords stored as djb2 hashes (a simple teaching hash, not secure for real credentials)
- Automatic administrator initialization

### Account Management
- Create new bank accounts
- View account records
- Store account holder information and balances

### Transaction Management
- Deposit funds into accounts
- Withdraw funds with balance verification
- Record transaction history with timestamps

### Loan Processing
- Apply for loans
- Calculate total payable amount using compound interest
- Store loan records

### Transaction Analytics
The system analyzes transaction data and provides statistical insights including:

- Total number of transactions
- Average transaction amount
- Variance
- Standard deviation

### Activity Logging
System operations are logged including:

- Admin login
- Account creation
- Deposits and withdrawals
- Loan processing
- Analytics generation
- System exit

## Technologies Used
- C Programming Language
- Standard C Libraries
- File-based persistent storage

## System Data Files

| File | Purpose |
|-----|-----|
| bank_users.dat | Authentication records |
| accounts.dat | Bank account data |
| transactions.dat | Transaction records |
| loans.dat | Loan records |
| bank_logs.txt | System activity logs |

## Build and run

Needs a C compiler (gcc or clang) and make.

```bash
make            # builds ./banking_management_system with -std=c11 -Wall -Wextra -Wpedantic
./banking_management_system
make test       # smoke test: wrong password, invalid menu input, normal exit, CRLF input, overlong entry
```

Without make: `gcc -std=c11 -O2 banking_management_system.c -o banking_management_system -lm`. The program creates its `.dat` data files and its log file on first run.

Every entry is read as a whole line and checked, so typing a letter where a number is expected asks again instead of looping forever. An entry longer than its field is refused and asked for again instead of being cut short, and input with Windows line endings works. GitHub Actions builds the program with gcc and clang, with warnings treated as errors, and runs the smoke test on every push and pull request.

## Project Report

Design and feature walkthrough: [docs/SBFMS-project-report.pdf](docs/SBFMS-project-report.pdf)

## Default Admin Login

Created automatically on first run.

Username: admin  
Password: admin123

The password is stored as a djb2 hash, which is fine for a classroom exercise but not for real accounts; change the default password before using the program with real data.

## Program Menu

1. Create Account  
2. View Accounts  
3. Deposit  
4. Withdraw  
5. Apply Loan  
6. Transaction Analytics  
7. Exit  

## Learning Objectives

This project demonstrates:

- Banking system simulation
- File handling in C
- Authentication using hashing
- Financial transaction processing
- Loan calculation using compound interest
- Statistical analytics
- Console-based financial management applications

## Author
Jisan

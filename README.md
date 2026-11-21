# Smart Banking & Financial Transaction Management System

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

## Build and Run

Needs a C compiler (gcc or clang).

```bash
gcc banking_management_system.c -o banking_management_system -lm
./banking_management_system
```

On macOS, `-lm` is optional. The program creates its `.dat` data files and log file on first run.

## Project Report

Design and feature walkthrough: [docs/SBFMS-project-report.pdf](docs/SBFMS-project-report.pdf)

## Default Admin Login

Created automatically on first run.

Username: admin  
Password: admin123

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

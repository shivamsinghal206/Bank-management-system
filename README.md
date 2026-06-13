# Bank Management System — C++

A fully functional, console-based banking application built with modern C++ (C++17).

---

## Features

| Feature | Details |
|---|---|
| **Account Creation** | Savings / Current, auto-generated account number, PIN setup |
| **Deposit** | Unlimited deposits with optional notes |
| **Withdrawal** | Balance-checked withdrawals with insufficient-fund guard |
| **Fund Transfer** | Inter-account transfer with beneficiary confirmation |
| **Balance Inquiry** | Live balance + last 5 mini-statement |
| **Full Statement** | Complete transaction history with timestamps |
| **Change PIN** | Secure PIN update with confirmation |
| **Close Account** | Soft-delete with remaining balance notification |
| **Admin View** | Lists all accounts with balances and statuses |
| **File Persistence** | All data saved to `bank_data.txt` automatically |

---

## OOP Concepts Used

| Concept | Where Applied |
|---|---|
| **Encapsulation** | `Account` private members with getter methods |
| **Inheritance** | `Account` inherits from abstract `BankEntity` |
| **Polymorphism** | `display()` as pure virtual in `BankEntity` |
| **Abstraction** | `Bank` class hides implementation details |
| **Composition** | `Account` contains a `vector<Transaction>` |

---

## Build & Run

### Requirements
- GCC / G++ with C++17 support (`g++ --version` ≥ 7)
- Make (optional)

### Compile
```bash
# Using Make
make

# Or directly
g++ -std=c++17 -Wall -o bank bank.cpp
```

### Run
```bash
./bank
```

### Clean
```bash
make clean   # removes binary and bank_data.txt
```

---

## File Format (`bank_data.txt`)

```
<nextAccountNumber>
ACCOUNT
<accountNumber>
<holderName>
<pin>
<balance>
<accountType>
<createdAt>
<active: 1|0>
<transactionCount>
<type>|<amount>|<balanceAfter>|<timestamp>|<note>
...
ACCOUNT
...
```

---

## Menu Reference

```
1. Open New Account       — Create SAVINGS or CURRENT account
2. Deposit Money          — Add funds to your account
3. Withdraw Money         — Withdraw (with balance check)
4. Check Balance          — View balance + mini statement
5. Fund Transfer          — Transfer to another account
6. Full Account Statement — View entire transaction history
7. Change PIN             — Update your 4-6 digit PIN
8. Close Account          — Deactivate the account
9. View All Accounts      — Admin: see all accounts
0. Exit                   — Quit the program
```

---

## Security Notes

- PIN validation prevents unauthorised access to every operation.
- Account closure is a soft-delete (data retained, marked inactive).
- All mutations are immediately persisted to disk.
- **Production enhancement**: Replace plain-text PIN storage with a salted hash (e.g., SHA-256 via OpenSSL).

---

## Class Diagram

```
BankEntity  (abstract)
    │
    └── Account
            │── accountNumber
            │── holderName
            │── pin
            │── balance
            │── accountType
            │── transactions : vector<Transaction>
            │
            └── deposit() / withdraw() / transferOut() / transferIn()

Transaction
    │── type / amount / balanceAfter / timestamp / note
    └── serialize() / deserialize()

Bank
    │── accounts : vector<Account>
    │── createAccount() / depositMoney() / withdrawMoney()
    │── transferFunds() / checkBalance() / viewFullStatement()
    └── saveToFile() / loadFromFile()
```

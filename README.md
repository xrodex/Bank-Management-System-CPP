# Bank Management System (C++ / OOP)

A console-based **bank management system** written in modern C++ with a clean, layered, object-oriented design.
It started as a single procedural `.cpp` file and grew into a multi-module application with clients, users & permissions,
transfers, an ATM, and a currency exchange module, all rendered with one unified console UI.

<p align="center">
  <img src="docs/project-infographic.png" alt="Project overview" width="560">
</p>

## Highlights

| | |
|---|---|
| **36 classes** | Layered architecture: `Lib`, `Core`, `UI/Client`, `UI/User`, `Currency Exchange` |
| **4 modules** | Clients, Users, ATM, Currency Exchange |
| **Permissions** | Bitmask-based access control (8 flags + full access) |
| **Unified UI** | One consistent 64-column console design for every screen |
| **File storage** | Plain-text data files with a `#//#` field separator |

## Features

**Clients**: list, add, delete, update, find, with a card view and a table view.

**Transactions**: deposit, withdraw, total balances, **transfer between accounts** with a persistent **Transfer Log**.

**Users & access control**: add / list / update / delete / find users, per-user permissions (bitmask),
**Login Register** (who logged in and when), limited login attempts, basic password encryption.

**ATM**
- Quick withdrawal and normal withdrawal (multiples of 5)
- Deposit and balance check
- **Mini Statement**: the last 5 ATM operations of the account
- **PIN lock**: the account is locked after 3 wrong PIN attempts
- **Daily withdrawal limit** (default 5000, configurable)

**Currency Exchange**: currency list, find by code or country, update a rate, and a currency calculator.

## Screen previews

Real output of the application (sample data):

```text
+==============================================================+
|                        BANKING SYSTEM                        |
+--------------------------------------------------------------+
|                         FIND CLIENT                          |
+--------------------------------------------------------------+
| User : admin                 Date : 6/12/2026                |
+==============================================================+

  Account Number  :
+--------------------------------------------------------------+
| [ SUCCESS ] Client found.                                    |
+--------------------------------------------------------------+

+-- CLIENT CARD -----------------------------------------------+
| Account No.     : A101                                       |
| Full Name       : Layla Hassan                               |
| First Name      : Layla                                      |
| Last Name       : Hassan                                     |
| Email           : layla.hassan@example.com                   |
| Phone           : 01011110001                                |
| PIN Code        : 1234                                       |
| Balance         : $5200.00                                   |
+--------------------------------------------------------------+


+--------------------------------------------------------------+
```

```text
+==============================================================+
|                        BANKING SYSTEM                        |
+--------------------------------------------------------------+
|                        MINI STATEMENT                        |
+--------------------------------------------------------------+
| User : admin                 Date : 6/12/2026                |
+==============================================================+

+------------+----------+----------+------------+--------------+
| Date       | Time     | Type     |     Amount |      Balance |
+------------+----------+----------+------------+--------------+
| 6/12/2026  | 18:24:33 | Withdraw |      40.00 |      5410.00 |
| 6/12/2026  | 18:24:33 | Deposit  |     250.00 |      5450.00 |
+------------+----------+----------+------------+--------------+

  Current Balance : $5410.00


+--------------------------------------------------------------+
```

## Project structure

```text
src/
|-- BANKING SYSTEM.cpp            # entry point (main)
|-- Lib/                          # reusable helpers
|   |-- clsDate.h  clsInputValidate.h  clsPeriod.h  clsString.h  clsUtil.h
|-- Core/                         # domain model
|   |-- clsPerson.h  clsUser.h  clsBankClient.h  Global.h
|-- Currency Exchange/
|   |-- clsCurrency.h  clsCurrencyExchangeMainScreen.h  clsCurrenciesListScreen.h
|   |-- clsFindCurrencyScreen.h  clsUpdateCurrencyRateScreen.h  clsCurrencyCalculatorScreen.h
|-- UI/
    |-- clsScreen.h  clsMainScreen.h  clsATMScreen.h
    |-- Client/  clsAddNewClientScreen.h  clsClientListScreen.h  clsDeleteClientScreen.h
    |            clsUpdateClientScreen.h  clsFindClientScreen.h  clsTransactionsScreen.h
    |            clsDepositScreen.h  clsWithdrawScreen.h  clsTransferScreen.h
    |            clsTransferLogScreen.h  clsTotalBalancesScreen.h
    |-- User/    clsLoginScreen.h  clsLoginRegisterScreen.h  clsManageUsersScreen.h
                 clsListUsersScreen.h  clsAddNewUserScreen.h  clsUpdateUserScreen.h
                 clsDeleteUserScreen.h  clsFindUserScreen.h
```

See [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md) for class relationships, data formats and design notes.

## Getting started

**Requirements:** Windows, Visual Studio 2022 or newer (MSVC). The code uses `system("cls")`, `localtime_s` and the MSVC `__declspec(property)` extension, so it is Windows/MSVC only.

1. Clone the repository and open the solution in Visual Studio.
2. Build for `x64` (Debug or Release).
3. Copy the files from [`data-sample/`](data-sample) into the program's **working directory** (by default the project folder).
4. Run, then sign in with one of the sample users:

| Username | Password | Access |
|---|---|---|
| `admin` | `admin123` | Full access |
| `teller` | `teller123` | List clients, find client, transactions |

ATM sample accounts: `A101` / `1234`, `A102` / `4321`, `A103` / `1111`, `A104` / `2580`, `A105` / `9999`.

> The credentials above exist only in the sample data. Never commit real client or user data.

## Permissions

Permissions are stored as one integer per user; `-1` means full access.

| Flag | Value | Flag | Value |
|---|---|---|---|
| List clients | 1 | Find client | 16 |
| Add client | 2 | Transactions | 32 |
| Delete client | 4 | Manage users | 64 |
| Update client | 8 | Login register | 128 |

Example: the `teller` user has `1 + 16 + 32 = 49`.

## Data files

| File | Purpose |
|---|---|
| `Clients.txt`, `Users.txt` | Clients and users |
| `Currencies.txt` | Exchange rates (per 1 USD) |
| `LoginRegister.txt`, `TransferLog.txt` | Audit logs |
| `ATMTransactions.txt`, `ATMLockedAccounts.txt` | Created automatically by the ATM |

To unlock an ATM account, delete its line from `ATMLockedAccounts.txt`.

## Known limitations

- Windows only (console API calls and MSVC extensions).
- Data lives in plain-text files; there is no database.
- Password "encryption" is a simple character shift for learning purposes. It is **not** secure. Use salted hashing (for example bcrypt or Argon2) in a real system.
- Client PINs are stored as plain text in the sample design.
- No automated tests yet.

## Roadmap

- [ ] Replace text files with SQLite
- [ ] Hash passwords and PINs
- [ ] Unit tests for the core classes
- [ ] Mini Statement that also includes transfers and staff-side operations
- [ ] Unlock-account option inside the application

## What I learned

Splitting responsibilities into classes, folders and layers made every later feature (transfers, ATM rules, currency exchange)
cheaper to add than the first version was to write.

## Arabic summary

نظام بنكي بالـ Console مكتوب بـ C++ (OOP): إدارة عملاء ومستخدمين بصلاحيات، تحويلات مع سجل، ATM (كشف حساب مختصر، قفل PIN، حد سحب يومي)، ووحدة لتبادل العملات. بدأ كملف واحد وتحوّل لـ 36 كلاس في هيكل واضح.

## License

[MIT](LICENSE)

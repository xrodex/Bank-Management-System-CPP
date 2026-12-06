# Architecture

## Layers

| Layer | Folder | Responsibility |
|---|---|---|
| Library | `Lib/` | Dates, strings, utilities (encryption, random keys), periods, input validation (templates) |
| Core | `Core/` | Domain model: `clsPerson`, `clsUser`, `clsBankClient`, and global state (`CurrentUser`) |
| UI base | `UI/clsScreen.h` | Common header (`_DrawScreenHeader`), access-rights check |
| Screens | `UI/Client`, `UI/User`, `Currency Exchange` | One class per screen |
| Entry | `BANKING SYSTEM.cpp` | Starts the login loop |

## Class relationships

```text
clsPerson
 |-- clsUser          (login, permissions, login register)
 |-- clsBankClient    (balance, deposit, withdraw, transfer, transfer log)

clsScreen  (protected base of every screen)
 |-- clsLoginScreen, clsMainScreen, clsATMScreen
 |-- Client screens   (add, list, delete, update, find, transactions, deposit, withdraw, transfer, transfer log, total balances)
 |-- User screens     (manage, list, add, update, delete, find, login register)
 |-- Currency screens (menu, list, find, update rate, calculator)

clsCurrency   (standalone: loads, searches and updates Currencies.txt)
```

Screens are mostly `static` classes: each exposes one public `Show...Screen()` method and keeps its helpers `private`.

## Screen flow

`main` -> `clsLoginScreen` -> `clsMainScreen` -> feature screens / sub-menus (Transactions, Manage Users, ATM, Currency Exchange).
Each feature screen checks the required permission first (`CheckAccessRights`).

## Data format

Fields are separated by `#//#`, one record per line.

```text
Clients.txt          FirstName#//#LastName#//#Email#//#Phone#//#AccountNumber#//#PinCode#//#Balance
Users.txt            FirstName#//#LastName#//#Email#//#Phone#//#Username#//#Password(encrypted)#//#Permissions
Currencies.txt       Country#//#Code#//#Name#//#RateToUSD
LoginRegister.txt    DateTime#//#Username#//#Password(encrypted)#//#Permissions
TransferLog.txt      DateTime#//#SourceAccount#//#DestinationAccount#//#Amount#//#SourceBalanceAfter#//#DestinationBalanceAfter#//#Username
ATMTransactions.txt  Date#//#Time#//#Account#//#Type#//#Amount#//#BalanceAfter
ATMLockedAccounts.txt  one account number per line
```

## ATM rules

| Rule | Where to change it |
|---|---|
| Daily withdrawal limit (5000) | `_DailyWithdrawalLimit()` in `clsATMScreen.h` |
| Max wrong PIN attempts (3) | `_MaxPINAttempts()` in `clsATMScreen.h` |
| Data file names | `_TransactionsFileName()`, `_LockedAccountsFileName()` |

The daily limit is computed from `ATMTransactions.txt` (sum of today's `Withdraw` rows), so it resets automatically each day.

## UI design system

Every screen uses the same building blocks: a 64-column header (brand, title, user and date), menu boxes, key/value cards,
tables, and `[ SUCCESS ]` / `[ ERROR ]` / `[ NOTICE ]` banners.

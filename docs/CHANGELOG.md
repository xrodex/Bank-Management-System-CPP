# Changelog

## v3: ATM, Currency Exchange, final structure
- ATM moved into a class (`clsATMScreen`) with Mini Statement, PIN lock after 3 attempts and a daily withdrawal limit
- Currency Exchange module: list, find, update rate, calculator
- `clsInputValidate` rewritten with template functions
- Classes reorganized into folders: `Lib`, `Core`, `UI/Client`, `UI/User`, `Currency Exchange`

## v2: OOP rewrite
- Procedural structs and global functions replaced by classes (`clsPerson`, `clsUser`, `clsBankClient`, ...)
- One screen class per feature, inheriting `clsScreen`
- Permissions bitmask, Login Register, transfers with Transfer Log
- Unified console UI across all screens

## v1: Procedural prototype
- Single `.cpp` file, structs and global functions
- Clients, users, simple transactions, basic ATM

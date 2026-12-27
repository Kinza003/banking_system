K BANK

1. PROJECT OVERVIEW
K Bank is a console-based banking application developed in C. It allows
customers to create and manage bank accounts and perform basic banking
transactions. It also provides administrative account and balance reports.

2. MAJOR FEATURES
- Create customer accounts and generate account numbers.
- Customer login and dashboard.
- Deposit, withdraw and transfer money.
- View transaction history and account details.
- Delete accounts and transaction history.
- Admin login, view all accounts and generate bank/account summaries.
- Input validation, error handling and a coloured console interface.


3. REQUIREMENTS
- Operating system: Windows
- Compiler: GCC (MinGW)
- Required headers/libraries: Standard C headers, Windows.h and direct.h
- No additional third-party library is required.

4. COMPILATION AND EXECUTION

A. VS Code (GCC / MinGW)
1. Open the KHT_Bank main folder in VS Code.
2. Open the integrated terminal.
3. Compile:
       gcc bank.c
5. Run:
       .\a.exe

B. Dev-C++
1. Open bank.c file in dev c++;
2. Select Execute > Compile & Run (F11).

5. PROJECT FILES
- bank.c: Main source file containing the program entry point, menus,
  customer and admin operations, validation, transaction processing,
  reporting and console display utilities.
- README.txt: Project information and instructions.

6. SAMPLE ADMIN LOGIN
Admin ID: admin123
Password: KHT@123

Customer login details are created through Create New Account. Customers use
the generated account number and the PIN selected during account creation.

7. PROGRAMMING TOPIC MAPPING
- Functions: Separate functions handle menus, account operations, validation,
  reports and file operations.
- One-dimensional arrays: The balance array in bankBalanceSummary() stores
  balances for total, highest, lowest and average calculations.
- Two-dimensional arrays: accountData[100][4] in accountsSummary() stores
  account number, balance, deposit count and withdrawal count.
- Strings: Character arrays store names, phone numbers, PINs and transaction
  types; string functions support validation and comparisons.
- Pointers: File pointers handle files; pointer parameters and dereferencing
  are used to update balances.
- Structures: Account and Transaction structures organize related records.
- File handling: account.dat stores account records; transaction.dat stores
  transaction records. The program reads, appends and updates these files.
  temp.dat and tempdata.dat are temporary files used during deletion.

8. DATA FILE FORMAT
- account.dat: Binary records based on struct Account. Each record stores
  account number, customer name, phone, PIN and balance.
- transaction.dat: Binary records based on struct Transaction. Each
  record stores account number, transaction type, amount and updated balance.
- temp.dat and tempdata.dat: Temporary binary files used when
  rewriting account and transaction records during deletion.

9. KNOWN LIMITATIONS
- The application is designed for Windows because it uses Windows-specific
  headers and console functions.
- This is an academic demonstration project. Use fictional/sample information
  only.

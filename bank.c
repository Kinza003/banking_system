#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>

// ============================================================
// ADMIN CREDENTIALS
// ============================================================
const char ADMIN_ID[] = "admin123";
const char ADMIN_PASSWORD[] = "KHT@123";

// ============================================================
// GLOBAL VARIABLES
// ============================================================
int choice;
int valid;
int hasAlphabet;

// ============================================================
// STRUCTURES
// ============================================================

// Stores the information of each bank account
struct Account {
    int accountNumber;
    char full_name[50];
    char phone[13];
    char pin[6];
    int balance;
};

// Stores the details of each financial transaction
struct Transaction {
    int accountNumber;
    char type[20];
    int amount;
    int updatedBalance;
};

// ============================================================
// FUNCTION PROTOTYPES
// ============================================================

void mainMenu();
void customerDashboard(char name[], int accountNumber);
void customerDashboardMenu(char name[]);
void createAccount();

int generateAccountNumber();
void loginUser();
void depositMoney(int accountNumber, char name[]);
void depositToBalance(int *balance, int amount);
void withdrawMoney(int accountNumber, char name[]);
void withdrawFromBalance(int *balance, int amount);
void transactionMoney(int accountNumber, char name[]);
void saveTransaction(int accountNumber, char type[], int amount, int updatedBalance);
void viewTransactionHistory(int accountNumber, char name[]);
void deleteTransactionHistory(int accountNumber);
void accountDetails(int accountNumber, char name[]);
int deleteAccount(int accountNumber, char name[]);

void adminLogin();
void adminDashboardMenu();
void adminDashboard();
void bankBalanceSummary();
void accountsSummary();
void viewAllAccounts();
void aboutBank();

// Input validation functions
void getValidString(char str[], int size, char msg[], char type[]);
void getValidNumber(char num[], int size, char msg[], char type[]);

// Display and utility functions
void pressEnterToContinue(char str[]);
void printLogo();
void setColor(int color);


// ============================================================
// FUNCTION: main()
// PURPOSE: Controls the main program and handles main menu choices
// ============================================================

int main() {
    printLogo();
    mainMenu();

    do {
        printf("\n? Enter your choice: ");
        scanf("%d", &choice);

        // Clear the input buffer
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);

        // Perform an operation according to the user's choice
        switch (choice) {
            case 1: {
                printLogo();
                createAccount();
                break;
            }

            case 2: {
                printLogo();
                loginUser();
                break;
            }

            case 3: {
                printLogo();
                adminLogin();
                break;
            }

            case 4: {
                printLogo();
                aboutBank();
                break;
            }

            case 5: {
                printLogo();
                setColor(11);
                printf("\n\n\t\t=================== THANK YOU FOR USING K BANK ===================\n\n");
                setColor(7);
                break;
            }

            default: {
                setColor(12);
                printf("\n[!] Invalid Choice!\n");
                setColor(7);
            }
        }

    } while (choice != 5);

    return 0;
}

// -------------------- END OF FUNCTION: main() --------------------


// ============================================================
// FUNCTION: mainMenu()
// PURPOSE: Displays the main menu of KHT Bank
// ============================================================

void mainMenu() {
    printf("\n\n\t\t\t\tYour Money. Your Trust. Our Commitment.\n\n");
    setColor(11);
    printf("\t\t\t=================== MAIN MENU ===================\n");
    setColor(7);
    
    printf("\n\t\t\t\t\t1. Create New Account");
    printf("\n\t\t\t\t\t2. Login To Account");
    printf("\n\t\t\t\t\t3. Admin Login");
    printf("\n\t\t\t\t\t4. About Bank");
    printf("\n\t\t\t\t\t5. Exit Program\n\n");

    setColor(11);
    printf("\t\t\t==================================================\n");
    setColor(7);
}

// -------------------- END OF FUNCTION: mainMenu() --------------------


// ============================================================
// FUNCTION: customerDashboardMenu()
// PURPOSE: Displays the available options for a logged-in customer
// ============================================================

void customerDashboardMenu (char name[]) {
    setColor(11);
    printf("\n\n\t\t=================== CUSTOMER DASHBOARD ===================\n");
    setColor(7);
        
    // Display the logged-in customer's name
    setColor(11);
    printf("\n\t\t\t\t    Welcome, %s!\n", name);
    setColor(7);

    printf("\n\t\t\t\t    1. Deposit Money");
    printf("\n\t\t\t\t    2. Withdraw Money");
    printf("\n\t\t\t\t    3. Transfer Money");
    printf("\n\t\t\t\t    4. Transaction History");
    printf("\n\t\t\t\t    5. Account Details");
    printf("\n\t\t\t\t    6. Delete Account");
    printf("\n\t\t\t\t    7. Logout\n");
}

// -------------------- END OF FUNCTION: customerDashboardMenu() --------------------


// ============================================================
// FUNCTION: customerDashboard()
// PURPOSE: Handles all customer dashboard operations
// ============================================================

void customerDashboard(char name[], int accountNumber) {
    int dashboardChoice;

    customerDashboardMenu(name);

    do {
        printf("\n? Enter your choice: ");
        scanf("%d", &dashboardChoice);

        // Clear the input buffer
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);

        // Execute the selected customer operation
        switch(dashboardChoice) {
            case 1: {
                printLogo();
                depositMoney(accountNumber, name);
                break;
            }

            case 2: {
                printLogo();
                withdrawMoney(accountNumber, name);
                break;
            }

            case 3: {
                printLogo();
                transactionMoney(accountNumber, name);
                break;
            }

            case 4: {
                printLogo();
                viewTransactionHistory(accountNumber, name);
                break;
            }

            case 5: {
                printLogo();
                accountDetails(accountNumber, name);
                break;
            }

            case 6: {
                printLogo();

                // Return to the main menu if the account is deleted
                if (deleteAccount(accountNumber, name) == 1) {
                    mainMenu();
                    return;
                }
                break;
            }

            case 7: {
                setColor(14);
                printf("\nLogging Out....\n");
                setColor(7);
                Sleep(2000);
                printLogo();
                mainMenu();
                return;
            }

            default: {
                setColor(12);
                printf("\n[!] Invalid Choice!\n");
                setColor(7);
            }
        }

    } while (dashboardChoice != 7);
}

// -------------------- END OF FUNCTION: customerDashboard() --------------------


// ============================================================
// FUNCTION: createAccount()
// PURPOSE: Registers a new customer and saves account information
// ============================================================

void createAccount() {

    // Open the account file in append binary mode
    FILE *fptr = fopen("account.dat", "ab");

    if (fptr == NULL) {
        setColor(12);
        printf("\n*Error: Something went wrong! File cannot open.\n");
        setColor(7);
        pressEnterToContinue("Main Menu");
        printLogo();
        mainMenu();
        return;
    }

    struct Account account;

    setColor(11);
    printf("\n\n\t\t=================== NEW CUSTOMER REGISTRATION ===================\n");
    setColor(7);
    
    // Get and validate the customer's full name
    getValidString(account.full_name, 50, "1. Enter your full name: ", "Name");

    // Get and validate the customer's phone number
    getValidNumber(account.phone, 13, "2. Enter your phone number (without dashes): ", "Phone number");

    // Get and validate the customer's four-digit PIN
    getValidNumber(account.pin, 6, "3. Create a 4 digit PIN: ", "PIN");

    // Get the initial deposit amount
    do {
        valid = 1;
        printf("\n4. Enter initial amount for deposit: ");

        // Check whether the entered value is a valid integer
        if (scanf("%d", &account.balance) != 1) {
            while (getchar() != '\n');
            setColor(12);
            printf("\n[!] Error: Invalid Amount!\n");
            setColor(7);
            valid = 0;
            continue;
        }
        else {
            while(getchar() != '\n');
        }

        // The minimum initial deposit must be 1000 PKR
        if (account.balance < 1000) {
            valid = 0;
            setColor(12);
            printf("\n[!] Error: Invalid Amount! Minimum balance should be 1000.\n");
            setColor(7);
        }

    } while (valid != 1);

    // Generate a unique account number
    account.accountNumber = generateAccountNumber();

    // Save the new account record in the file
    if (fwrite(&account, sizeof(account), 1, fptr) == 1) {
        setColor(10);
        printf("\n\t\t\t[+] Congratulations! Account Created Successfully.\n");
        setColor(7);
        printf("\n\t\tAccount Id: %d | PIN: %s | Holder Name: %s | Balance: %d PKR\n\n",
               account.accountNumber, account.pin, account.full_name, account.balance);

        setColor(11);
        printf("\t    =================================================================================\n");
        setColor(7);
    
        fclose(fptr);

        printf("\nWould you like to login to your account now?\n");
        printf("\n1. Login Account\t2. Main Menu\n");
        
        // Ask the customer whether they want to login immediately
        do {
            valid = 1;
            printf("\n? Enter your choice: ");

            if (scanf("%d", &choice) != 1) {
                while(getchar() != '\n');
                setColor(12);
                printf("\n[!] Enter valid number\n");
                setColor(7);
                valid = 0;
                continue;
            }
            else {
                while(getchar() != '\n');
            }

            switch (choice) {
                case 1: {
                    printLogo();
                    loginUser();
                    return;
                }

                case 2: {
                    printLogo();
                    mainMenu();
                    return;
                }

                default: {
                    setColor(12);
                    printf("\n[!] Invalid choice\n");
                    setColor(7);
                    valid = 0;
                }
            }

        } while (valid != 1);
    }
    else {
        setColor(12);
        printf("\n[!] Error: Account could not be saved!\n");
        setColor(7);
        fclose(fptr);
    }
}

// -------------------- END OF FUNCTION: createAccount() --------------------


// ============================================================
// FUNCTION: getValidString()
// PURPOSE: Accepts a string containing only alphabets and spaces
// ============================================================

void getValidString(char str[], int size, char msg[], char type[]) {

    do {
        hasAlphabet = 0;
        valid = 1;

        printf("\n%s", msg);

        // Read the complete string, including spaces
        fgets(str, size, stdin);

        // Remove the newline character from the input
        str[strcspn(str, "\n")] = '\0';

        // Check whether the input is empty
        if (str[0] == '\0') {
            valid = 0;
            setColor(12);
            printf("\n[!] Error: %s is required!\n", type);
            setColor(7);
            continue;
        }

        // Check every character in the entered string
        int i;
        for (i = 0; str[i] != '\0'; i++) {
          
            if (isalpha((unsigned char)str[i])) {
                hasAlphabet = 1;
            }
            else if (str[i] != ' ') {
                valid = 0;
                setColor(12);
                printf("\n[!] Error: Invalid %s! Only alphabets and space are allowed.\n", type);
                setColor(7);
                break;
            }
        }

        // Reject input containing only spaces
        if (valid && !hasAlphabet) {
            valid = 0;
            setColor(12);
            printf("\n[!] Error: Name cannot contain only spaces!\n");
            setColor(7);
        }

    } while (valid != 1);
}

// -------------------- END OF FUNCTION: getValidString() --------------------


// ============================================================
// FUNCTION: getValidNumber()
// PURPOSE: Accepts numeric input containing only digits and
//          checks its required length
// ============================================================

void getValidNumber(char num[], int size, char msg[], char type[]) {

    do {
        valid = 1;

        printf("\n%s", msg);

        // Read the number as a string
        fgets(num, size, stdin);

        // Check whether the newline character was read
        if (strchr(num, '\n') == NULL) {

            // Clear remaining characters if the input is too long
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
        }

        // Remove the newline character
        num[strcspn(num, "\n")] = '\0';

        // Reject empty input
        if (num[0] == '\0') {
            valid = 0;
            setColor(12);
            printf("\n[!] Error: %s is required!\n", type);
            setColor(7);
            continue;
        }

        // Check that every character is a digit
        int i;
        for (i = 0; num[i] != '\0'; i++) {

            if (!isdigit((unsigned char)num[i])) {
                valid = 0;
                break;
            }
        }

        // Check whether the entered number has the required length
        if (strlen(num) != size - 2) {
            valid = 0;
        }

        if (!valid) {
            setColor(12);
            printf("\n[!] Error: Invalid %s! Must have %d digits.\n", type, size - 2);
            setColor(7);
        }

    } while (valid != 1);
}

// -------------------- END OF FUNCTION: getValidNumber() --------------------


// ============================================================
// FUNCTION: generateAccountNumber()
// PURPOSE: Generates the next account number by finding the
//          highest existing account number
// ============================================================

int generateAccountNumber () {

    // Open the account file in binary read mode
    FILE *fptr = fopen("account.dat", "rb");

    struct Account account;

    // The first account number starts from 1001
    int lastAccountNumber = 1000;

    // Return the first account number if the file does not exist
    if (fptr == NULL) {
        return 1001;
    }

    // Read all existing account records
    while(fread(&account, sizeof(account), 1, fptr) == 1) {

        // Find the highest account number
        if (account.accountNumber > lastAccountNumber) {
            lastAccountNumber = account.accountNumber;
        }
    }

    fclose(fptr);

    // Return the next available account number
    return lastAccountNumber + 1;
}

// -------------------- END OF FUNCTION: generateAccountNumber() --------------------


// ============================================================
// FUNCTION: loginUser()
// PURPOSE: Verifies the customer's account number and PIN
// ============================================================

void loginUser() {

    setColor(11);
    printf("\n\n\t\t=================== LOGIN TO YOUR ACCOUNT ===================\n");
    setColor(7);

    int enteredAccountNumber;
    char enteredPIN[6];

    int accountFound = 0;

    // Get and validate the account number
    do {
        valid = 1;
        printf("\n? Enter your account number: ");

        if (scanf("%d", &enteredAccountNumber) != 1) {
            while(getchar() != '\n');
            valid = 0;
            setColor(12);
            printf("\n[!] Error: Invalid account number.\n");
            setColor(7);
        }
        else {
            getchar();
        }

    } while (valid != 1);

    // Open the account file for reading
    FILE *fptr = fopen("account.dat", "rb");

    struct Account account;

    if (fptr == NULL) {
        setColor(12);
        printf("\nAccount doesn't exist!\n");
        setColor(7);
        pressEnterToContinue("Main Menu");
        printLogo();
        mainMenu();
        return;
    }

    // Search for the entered account number
    while (fread(&account, sizeof(account), 1, fptr) == 1) {

        if (account.accountNumber == enteredAccountNumber) {

            accountFound = 1;
            int attempts = 3;

            // Allow the customer a maximum of three PIN attempts
            while (attempts > 0) {

                getValidNumber(enteredPIN, 6, "? Enter 4 digit security PIN: ", "PIN");
            
                // Compare the entered PIN with the stored PIN
                if (strcmp(account.pin, enteredPIN) == 0) {

                    setColor(10);
                    printf("\n[+] Login Successful!\n");
                    setColor(7);
                    printf("\nYou have successfully logged in to KHT Bank.\n");
                    setColor(11);
                    printf("\nOpening Customer Dashboard...\n");
                    setColor(7);

                    fclose(fptr);
                    Sleep(2000);
                    printLogo();

                    // Open the customer's dashboard
                    customerDashboard(account.full_name, account.accountNumber);
                    return;
                }
                else {
                    attempts--;
                    setColor(12);
                    printf("\n[!] Incorrect security PIN.\n");
                    setColor(7);

                    if (attempts > 0) {
                        printf("[!] Attempts remaining: %d\n", attempts);
                    }
                    else {
                        setColor(12);
                        printf("\n[!] Maximum login attempts reached!\n");
                        setColor(7);
                    }
                }
            }

            fclose(fptr);

            setColor(11);
            printf("\nReturning to Main Menu...\n");
            setColor(7);
            Sleep(2000);
            printLogo();
            mainMenu();
            return;
        }
    }

    fclose(fptr);

    // Display an error if the account number does not exist
    if (!accountFound) {
        setColor(12);
        printf("\n[!] Account number %d not found.\n", enteredAccountNumber);
        setColor(7);
        printf("\n[1] Try again\t[2] Main Menu\n");

        while (1) {

            printf("\n? Enter your choice: ");
            scanf("%d", &choice);

            while(getchar() != '\n');

            switch (choice) {
                case 1: {
                    printLogo();
                    loginUser();
                    return;
                }

                case 2: {
                     printLogo();
                     mainMenu();
                     return;
                }
            }
            setColor(12);
            printf("\n[!] Invalid choice\n");
            setColor(7);
        }
    }
}

// -------------------- END OF FUNCTION: loginUser() --------------------


void depositToBalance(int *balance, int amount) {
    *balance += amount;
}

// ============================================================
// FUNCTION: depositMoney()
// PURPOSE: Adds money to the customer's account and saves the
//          updated balance and transaction record
// ============================================================

void depositMoney(int accountNumber, char name[]) {
    
    int depositAmount;

    setColor(11);
    printf("\n\n\t\t=================== DEPOSIT MONEY ===================\n");
    setColor(7);

    // Get a valid positive deposit amount
    do {
        valid = 1;
        printf("\nEnter deposit amount: ");

        if (scanf("%d", &depositAmount) != 1) {
            while (getchar() != '\n');
            setColor(12);
            printf("\n[!] Error: Please enter a valid integer amount!\n");
            setColor(7);
            valid = 0;
        }
        else {
            while (getchar() != '\n');

            if (depositAmount <= 0) {
                setColor(12);
                printf("\n[!] Error: Amount must be greater than zero!\n");
                setColor(7);
                valid = 0;
            }
        }

    } while (valid != 1);

    // Open the account file in read and update mode
    FILE *fptr = fopen("account.dat", "rb+");

    if (fptr == NULL) {
        setColor(12);
        printf("\n[!] Error: Unable to open account file!\n");
        setColor(7);
        pressEnterToContinue("Customer Dashboard");
        printLogo();
        customerDashboardMenu(name);
        return;
    }

    struct Account account;

    // Search for the customer's account
    while (fread(&account, sizeof(account), 1, fptr) == 1) {

        if (account.accountNumber == accountNumber){

            // Add the deposit amount to the current balance
            depositToBalance(&account.balance, depositAmount);

            // Move the file pointer back to the current record
            fseek(fptr, -(long)sizeof(account), SEEK_CUR);

            // Update the account record in the file
            if (fwrite(&account, sizeof(account), 1, fptr) == 1) {

                setColor(10);
                printf("\n[+] Deposit Successful!\n");
                setColor(7);
                printf("\nDeposited Amount: %d PKR", depositAmount);
                printf("\nUpdated Balance: %d PKR\n", account.balance);

                // Save the deposit transaction in transaction.dat
                saveTransaction(account.accountNumber, "Deposit", depositAmount, account.balance);
            }

            break;
        }
    }

    fclose(fptr);

    pressEnterToContinue("Customer Dashboard");
    printLogo();
    customerDashboardMenu(name);

    return;
}

// -------------------- END OF FUNCTION: depositMoney() --------------------

void withdrawFromBalance(int *balance, int amount) {
    *balance -= amount;
}

// ============================================================
// FUNCTION: withdrawMoney()
// PURPOSE: Deducts money from the customer's account after
//          checking the available balance
// ============================================================

void withdrawMoney(int accountNumber, char name[]) {

    int withdrawAmount;

    setColor(11);
    printf("\n\n\t\t=================== WITHDRAW MONEY ===================\n");
    setColor(7);
    
    // Get a valid positive withdrawal amount
    do {
        valid = 1;
        printf("\n? Enter withdraw amount: ");

        if (scanf("%d", &withdrawAmount) != 1) {
            while(getchar() != '\n');
            setColor(12);
            printf("\n[!] Error: Please enter a valid integer amount!\n");
            setColor(7);
            valid = 0;
        }
        else {
            while(getchar() != '\n');

            if (withdrawAmount <= 0) {
                setColor(12);
                printf("\n[!] Error: Amount must be greater than zero!\n");
                setColor(7);
                valid = 0;
            }
        }

    } while (valid != 1);

    // Open the account file in read and update mode
    FILE *fptr = fopen("account.dat", "rb+");

    if (fptr == NULL) {
        setColor(12);
        printf("\n[!] Error: Unable to open account file!\n");
        setColor(7);
        pressEnterToContinue("Customer Dashboard");
        printLogo();
        customerDashboardMenu(name);
        return;
    }

    struct Account account;

    // Search for the customer's account
    while (fread(&account, sizeof(account), 1, fptr) == 1) {

        if (account.accountNumber == accountNumber){

            // Check whether the customer has enough balance
            if (account.balance >= withdrawAmount) {

                // Deduct the withdrawal amount
                withdrawFromBalance(&account.balance, withdrawAmount);

                // Move the file pointer back to the current record
                fseek(fptr, -(long)sizeof(account), SEEK_CUR);

                // Update the account record
                if (fwrite(&account, sizeof(account), 1, fptr) == 1) {

                    setColor(10);
                    printf("\n[+] Withdrawal Successful!\n");
                    setColor(7);
                    printf("\nWithdrawal Amount: %d PKR", withdrawAmount);
                    printf("\nUpdated Balance: %d PKR\n", account.balance);

                    // Save the withdrawal transaction
                    saveTransaction(account.accountNumber, "Withdrawal", withdrawAmount, account.balance);
                }
                else {
                    setColor(12);
                    printf("\n[!] Error: Unable to process withdrawal!\n");
                    setColor(7);
                }
            }
            else {
                setColor(12);
                printf("\n[!] Insufficient Balance.\n");
                setColor(7);
            }

            break;
        }
    }

    fclose(fptr);

    pressEnterToContinue("Customer Dashboard");
    printLogo();
    customerDashboardMenu(name);

    return;
}

// -------------------- END OF FUNCTION: withdrawMoney() --------------------


// ============================================================
// FUNCTION: transactionMoney()
// PURPOSE: Transfers money from one account to another and
//          updates both account records
// ============================================================

void transactionMoney(int accountNumber, char name[]) {

    int recipientAccountNumber, transferAmount;
    int found = 0;

    // Store the file positions of sender and recipient records
    long senderPosition, recipientPosition;

    setColor(11);
    printf("\n\n\t\t=================== TRANSFER MONEY ===================\n");
    setColor(7);
    
    // Get the recipient's account number
    do {
        valid = 1;
        printf("\n? Enter recipient account number: ");

        if (scanf("%d", &recipientAccountNumber) != 1) {
            while(getchar() != '\n');
            setColor(12);
            printf("\n[!] Error: Please enter a number!\n");
            setColor(7);
            valid = 0; 
        }
        else {
            while(getchar() != '\n');
        }

    } while (valid != 1);

    // Open the account file in read and update mode
    FILE *fptr = fopen("account.dat", "rb+");

    if (fptr == NULL) {
        setColor(12);
        printf("\n[!] Error: Unable to open account file!\n");
        setColor(7);
        pressEnterToContinue("Customer Dashboard");
        printLogo();
        customerDashboardMenu(name);
        return;
    }

    struct Account sender;
    struct Account recipient;
    struct Account temp;

    // Search for both sender and recipient accounts
    while (fread(&recipient, sizeof(recipient), 1, fptr) == 1) {

        // Find and store the sender's account information
        if (recipient.accountNumber == accountNumber) {
            sender = recipient;

            // Save the starting position of the sender's record
            senderPosition = ftell(fptr) - sizeof(sender);
        }

        // Find and store the recipient's account information
        if (recipient.accountNumber == recipientAccountNumber) {

            found = 1;

            // Prevent transferring money to the same account
            if (recipient.accountNumber == accountNumber) {
                setColor(12);
                printf("\n[!] Cannot transfer money to the same account!\n");
                setColor(7);
                pressEnterToContinue("Customer Dashboard");
                printLogo();
                customerDashboardMenu(sender.full_name);
                fclose(fptr);
                return;
            }

            temp = recipient;

            // Save the starting position of the recipient's record
            recipientPosition = ftell(fptr) - sizeof(recipient);
        }
    }

    // Check whether the recipient account exists
    if (!found) {
        setColor(12);
        printf("\n[!] Account number %d not found.\n", recipientAccountNumber);
        setColor(7);
        pressEnterToContinue("Customer Dashboard");
        printLogo();
        customerDashboardMenu(sender.full_name);
        fclose(fptr);
        return;
    }

    // Restore the recipient's saved information
    recipient = temp;

    setColor(11);
    printf("\nTransfer From: %s -> To: %s\n", sender.full_name, recipient.full_name);
    setColor(7);
    printf("\nAvailable Balance: %d PKR\n", sender.balance);

    // Get a valid positive transfer amount
    do {
        valid = 1;
        printf("\n? Enter amount to transfer: ");

        if (scanf("%d", &transferAmount) != 1) {
            while(getchar() != '\n');
            setColor(12);
            printf("\n[!] Error: Please enter a valid integer amount!\n");
            setColor(7);
            valid = 0; 
        }
        else if (transferAmount <= 0) {
            setColor(12);
            printf("\n[!] Amount must be greater than zero!\n");
            setColor(7);
            valid = 0;
        }
        else {
            while(getchar() != '\n');
        }

    } while (valid != 1);

    // Check whether the sender has enough balance
    if (transferAmount > sender.balance) {
        setColor(12);
        printf("\n[!] Insufficient Balance!");
        setColor(7);
        pressEnterToContinue("Customer Dashboard");
        printLogo();
        customerDashboardMenu(sender.full_name);
        fclose(fptr);
        return;
    }

    // Deduct the amount from the sender's balance
    withdrawFromBalance(&sender.balance, transferAmount);

    // Add the amount to the recipient's balance
    depositToBalance(&recipient.balance, transferAmount);

    // Move to the sender's record and save the updated information
    fseek(fptr, senderPosition, SEEK_SET);
    fwrite(&sender, sizeof(sender), 1, fptr);

    // Save the sender's transaction history
    saveTransaction(sender.accountNumber, "Transfer Sent", transferAmount, sender.balance);

    // Move to the recipient's record and save the updated information
    fseek(fptr, recipientPosition, SEEK_SET);
    fwrite(&recipient, sizeof(recipient), 1, fptr);

    // Save the recipient's transaction history
    saveTransaction(recipient.accountNumber, "Transfer Received", transferAmount, recipient.balance);

    setColor(10);
    printf("\n[+] Fund Transfer Successful!\n");
    setColor(7);
    printf("\n%d PKR transferred to %s (Account Number: %d)\n", transferAmount, recipient.full_name, recipient.accountNumber);

    printf("\nYour Updated Balance: %d\n", sender.balance);

    pressEnterToContinue("Customer Dashboard");
    printLogo();
    customerDashboardMenu(sender.full_name);

    fclose(fptr);

    return; 
}

// -------------------- END OF FUNCTION: transactionMoney() --------------------


// ============================================================
// FUNCTION: saveTransaction()
// PURPOSE: Stores a transaction record in transaction.dat
// ============================================================

void saveTransaction(int accountNumber, char type[], int amount, int updatedBalance) {

    // Open the transaction file in append binary mode
    FILE *fptr = fopen("transaction.dat", "ab");

    if (fptr == NULL) {
        setColor(12);
        printf("\n[!] Unable to open transaction file!\n");
        setColor(7);
        return;
    }

    struct Transaction transaction;

    // Assign the transaction details
    transaction.accountNumber = accountNumber;
    strcpy(transaction.type, type);
    transaction.amount = amount;
    transaction.updatedBalance = updatedBalance;

    // Write the transaction record to the file
    if (fwrite(&transaction, sizeof(transaction), 1, fptr) != 1) {
        setColor(12);
        printf("\n[!] Error: Transaction could not be saved!\n");
        setColor(7);
    }

    fclose(fptr);
}

// -------------------- END OF FUNCTION: saveTransaction() --------------------


// ============================================================
// FUNCTION: viewTransactionHistory()
// PURPOSE: Displays the latest five transactions of a customer
// ============================================================

void viewTransactionHistory(int accountNumber, char name[]) {

    int count = 0;
    int found = 0;

    // Open the transaction file in binary read mode
    FILE *fptr = fopen("transaction.dat", "rb");

    if (fptr == NULL) {
        setColor(12);
        printf("\n[!] Unable to open transaction file!\n");
        setColor(7);
        pressEnterToContinue("Customer Dashboard");
        printLogo();
        customerDashboardMenu(name);
        return;
    }

    struct Transaction transaction;    

    // First pass: Count transactions belonging to this account
    while (fread(&transaction, sizeof(transaction), 1, fptr) == 1) {

        if (transaction.accountNumber == accountNumber) {
            count++;
        } 
    }
    
    // Calculate the starting point for displaying the latest five records
    int start = count > 5? count - 5 : 0;
    int current = 0;

    // Move the file pointer back to the beginning of the file
    rewind(fptr);

    setColor(11);
    printf("\n\n\t\t=================== TRANSACTION HISTORY ===================\n");
    setColor(7);

    // Second pass: Display only this customer's latest transactions
    while (fread(&transaction, sizeof(transaction), 1, fptr) == 1) {

        if (transaction.accountNumber == accountNumber) {

            found = 1;

            // Display the transaction if it is among the latest five
            if (current >= start) {

                printf("\nTransaction Type: %s\n", transaction.type);
                printf("Amount: %d\n", transaction.amount);
                printf("Updated Balance: %d\n", transaction.updatedBalance);
                setColor(8);
                printf("----------------------------------------\n");
                setColor(7);
            }

            current++;
        }
    }

    // Display a message if the account has no transactions
    if (!found) {
        setColor(12);
        printf("\n[!] No transactions available yet.\n");
        setColor(7);
    }

    pressEnterToContinue("Customer Dashboard");
    printLogo();
    customerDashboardMenu(name);

    fclose(fptr);

    return;
}

// -------------------- END OF FUNCTION: viewTransactionHistory() --------------------


// ============================================================
// FUNCTION: accountDetails()
// PURPOSE: Displays the details of the logged-in customer's account
// ============================================================

void accountDetails(int accountNumber, char name[]) {

    setColor(11);
    printf("\n\n\t\t=================== Account Details ===================\n");
    setColor(7);

    // Open the account file in binary read mode
    FILE *fptr = fopen("account.dat", "rb");

    if (fptr == NULL) {
        setColor(12);
        printf("\n[!] Unable to open account file!\n");
        setColor(7);
        pressEnterToContinue("Customer Dashboard");
        printLogo();
        customerDashboardMenu(name);
        return;
    }

    struct Account account;

    // Search for the customer's account
    while (fread(&account, sizeof(account), 1, fptr) == 1) {

        if (account.accountNumber == accountNumber) {

            // Display the account information
            setColor(8);
            printf("\n\t\t   ------------------------------------------------\n");
            setColor(7);
            printf("\t\t     Account Number     : \t\t%d\n", account.accountNumber);
            printf("\t\t     Holder Name        : \t\t%s\n", account.full_name);
            printf("\t\t     Phone Number       : \t\t%s\n", account.phone);
            printf("\t\t     Balance            : \t\t%d PKR\n", account.balance);
            setColor(8);
            printf("\t\t   ------------------------------------------------\n");
            setColor(7);

            break;
        }
    }

    fclose(fptr);

    pressEnterToContinue("Customer Dashboard");
    printLogo();
    customerDashboardMenu(name);

    return;
}

// -------------------- END OF FUNCTION: accountDetails() --------------------


// ============================================================
// FUNCTION: deleteAccount()
// PURPOSE: Deletes a customer account and its transaction history
// ============================================================

int deleteAccount(int accountNumber, char name[]) {

    setColor(11);
    printf("\n\n\t\t=================== DELETE ACCOUNT ===================\n");
    setColor(7);

    char confirm;

    // Ask the customer to confirm account deletion
    do {
        printf("\nAre you sure you want to delete your account? (Account No. : %d) (Y/N): ", accountNumber);

        scanf(" %c", &confirm);

        // Clear the input buffer
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);

        // Cancel deletion if the customer enters N
        if (confirm == 'N' || confirm == 'n') {
            setColor(12);
            printf("\n[-] Account deletion cancelled!\n");
            setColor(7);
            pressEnterToContinue("Customer Dashboard");
            printLogo();
            customerDashboardMenu(name);
            return 0;
        }

        // Accept only Y or N
        if (confirm != 'Y' && confirm != 'y') {
            setColor(12);
            printf("\n[!] Invalid choice!\n");
            setColor(7);
        }

    } while (confirm != 'Y' && confirm != 'y');

    // Open the original account file for reading
    FILE *fptr = fopen("account.dat", "rb");

    if (fptr == NULL) {
        setColor(12);
        printf("\n[!] Unable to open account file!\n");
        setColor(7);
        pressEnterToContinue("Customer Dashboard");
        printLogo();
        customerDashboardMenu(name);
        return 0;
    }

    // Create a temporary file to store remaining accounts
    FILE *temp = fopen("temp.dat", "wb");

    if (temp == NULL) {
        setColor(12);
        printf("\n[!] Unable to create temporary file!\n");
        setColor(7);
        fclose(fptr);
        return 0;
    }

    struct Account account;
    int found = 0;

    // Read every account record from the original file
    while (fread(&account, sizeof(account), 1, fptr) == 1) {

        // Skip the account that needs to be deleted
        if (account.accountNumber == accountNumber) {
            found = 1;
            continue;
        }

        // Copy all other account records into the temporary file
        if (fwrite(&account, sizeof(account), 1, temp) != 1) {
            setColor(12);
            printf("\n[!] Unable to save records in temporary file.\n");
            setColor(7);
        }
    }

    fclose(temp);
    fclose(fptr);

    // Check whether the requested account was found
    if (!found) {
        remove("temp.dat");
        setColor(12);
        printf("\n[!] Account %d not found!\n", accountNumber);
        setColor(7);
        return 0;
    }

    // Replace the original file with the temporary file
    if (remove("account.dat") == 0) {

        if (rename("temp.dat", "account.dat") == 0) {

            setColor(10);
            printf("\n[+] Account %d deleted successfully.\n", accountNumber);
            setColor(7);

            // Delete all transactions related to this account
            deleteTransactionHistory(accountNumber);

            pressEnterToContinue("Main Menu");
            printLogo();

            return 1;
        }
        else {
            setColor(12);
            printf("\n[!] Unable to rename temporary file!\n");
            setColor(7);
        }
    }
    else {
        setColor(12);
        printf("\n[!] Unable to delete original account file!\n");
        setColor(7);
    }

    pressEnterToContinue("Customer Dashboard");
    printLogo();
    customerDashboardMenu(name);

    return 0;
}

// -------------------- END OF FUNCTION: deleteAccount() --------------------


// ============================================================
// FUNCTION: deleteTransactionHistory()
// PURPOSE: Removes all transaction records belonging to a
//          particular account
// ============================================================

void deleteTransactionHistory(int accountNumber) {

    // Open the original transaction file for reading
    FILE *fptr = fopen("transaction.dat", "rb");

    if (fptr == NULL) {
        setColor(12);
        printf("\n[!] Unable to open transaction file!\n");
        setColor(7);
        return;
    }

    // Create a temporary file for the remaining transactions
    FILE *temp = fopen("tempTransaction.dat", "wb");

    if (temp == NULL) {
        setColor(12);
        printf("\n[!] Unable to create temporary transaction file!\n");
        setColor(7);
        fclose(fptr);
        return;
    }

    struct Transaction transaction;
    int found = 0;

    // Read all transaction records
    while (fread(&transaction, sizeof(transaction), 1, fptr) == 1) {

        // Skip transactions belonging to the deleted account
        if (transaction.accountNumber == accountNumber) {
            found = 1;
            continue;
        }

        // Copy all other transactions into the temporary file
        if (fwrite(&transaction, sizeof(transaction), 1, temp) != 1) {
            setColor(12);
            printf("\n[!] Error writing transaction record!\n");
            setColor(7);

            fclose(fptr);
            fclose(temp);

            remove("tempTransaction.dat");

            return;
        }
    }

    fclose(temp);
    fclose(fptr);

    // No matching transaction records were found
    if (!found) {
        remove("tempTransaction.dat");
        return;
    }

    // Replace the original transaction file with the temporary file
    if (remove("transaction.dat") == 0) {

        if (rename("tempTransaction.dat", "transaction.dat") == 0) {
            return;
        }
        else {
            setColor(12);
            printf("\n[!] Unable to rename temporary transaction file!\n");
            setColor(7);
        }
    }
    else {
        setColor(12);
        printf("\n[!] Unable to delete original transaction file!\n");
        setColor(7);
    }

    return;
}

// -------------------- END OF FUNCTION: deleteTransactionHistory() --------------------


// ============================================================
// FUNCTION: adminLogin()
// PURPOSE: Verifies admin ID and password before opening the
//          admin dashboard
// ============================================================

void adminLogin() {

    setColor(11);
    printf("\n\n\t\t=================== ADMIN LOGIN ===================\n");
    setColor(7);

    char admin_id[20];
    char admin_password[20];
    int ch;

    // Verify the admin ID
    do {
        valid = 1;

        printf("\n? Enter admin id: ");
        scanf("%19s", admin_id);

        // Clear the input buffer
        while ((ch = getchar()) != '\n' && ch != EOF);

        // Compare the entered ID with the stored admin ID
        if (strcmp(admin_id, ADMIN_ID) != 0) {

            setColor(12);
            printf("\n[!] Invalid Admin ID!\n");
            setColor(7);
            printf("\n[1] Try again\t [2] Main Menu\n");

            int adminChoice;

            // Ask the admin whether to retry or return to the main menu
            do {
                printf("\n? Enter your choice: ");
                scanf("%d", &adminChoice);

                while ((ch = getchar()) != '\n' && ch != EOF);

                switch (adminChoice) {

                    case 1: {
                        valid = 0;
                        break;
                    }

                    case 2: {
                        setColor(11);
                        printf("\nReturning to Main Menu...\n");
                        setColor(7);
                        Sleep(2000);
                        printLogo();
                        mainMenu();
                        return;
                    }

                    default: {
                        setColor(12);
                        printf("\n[!] Invalid choice!\n");
                        setColor(7);
                    }
                }

            } while (adminChoice != 1 && adminChoice != 2);
        }

    } while (valid != 1);

    // Allow a maximum of three password attempts
    int attempts = 3;

    while (attempts > 0) {

        printf("\n? Enter Admin Password: ");
        scanf("%19s", admin_password);

        // Clear the input buffer
        while ((ch = getchar()) != '\n' && ch != EOF);

        // Compare the entered password with the stored password
        if (strcmp(admin_password, ADMIN_PASSWORD) == 0) {

            setColor(10);
            printf("\n[+] Successful Admin Login!\n");
            setColor(7);
            setColor(11);
            printf("\nOpening Admin Dashboard...\n");
            setColor(7);

            Sleep(2000);
            printLogo();

            adminDashboard();
            return;
        }
        else {

            attempts--;

            setColor(12);
            printf("\n[!] Incorrect Admin Password.");
            setColor(7);


            if (attempts > 0) {
                printf("\n[!] Attempts remaining: %d\n", attempts);
            }
            else {
                setColor(12);
                printf("\n[!] Maximum login attempts reached!\n");
                setColor(7);
            }
        }
    }

    setColor(11);
    printf("\nReturning to Main Menu...\n");
    setColor(7);
    Sleep(2000);
    printLogo();
    mainMenu();

    return;
}

// -------------------- END OF FUNCTION: adminLogin() --------------------


// ============================================================
// FUNCTION: adminDashboardMenu()
// PURPOSE: Displays the available options for the administrator
// ============================================================

void adminDashboardMenu() {

    setColor(11);
    printf("\n\n\t\t=================== ADMIN DASHBOARD ===================\n");
    setColor(7);
    printf("\n\t\t\t\t  Welcome, Admin!\n");

    printf("\n\t\t\t\t  1. View All Accounts");
    printf("\n\t\t\t\t  2. Bank Balance Summary");
    printf("\n\t\t\t\t  3. Accounts Summary");
    printf("\n\t\t\t\t  4. Logout\n");
}

// -------------------- END OF FUNCTION: adminDashboardMenu() --------------------


// ============================================================
// FUNCTION: adminDashboard()
// PURPOSE: Handles administrator dashboard operations
// ============================================================

void adminDashboard () {

    adminDashboardMenu();

    int adminChoice;

    do {

        printf("\n? Enter your choice: ");
        scanf("%d", &adminChoice);

        // Clear the input buffer
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
    
        // Perform the selected admin operation
        switch (adminChoice) {

            case 1: {
                printLogo();
                viewAllAccounts();
                break;
            }
                
            case 2: {
                printLogo();
                bankBalanceSummary();
                break;
            }

            case 3: {
                printLogo();
                accountsSummary();
                break;
            }
            
            case 4: {
                setColor(14);
                printf("\nLogging Out...\n");
                setColor(7);
                Sleep(2000);
                printLogo();
                mainMenu();
                return;
            }

            default: {
                setColor(12);
                printf("\n[!] Invalid Choice!\n");
                setColor(7);
            }
        }

    } while (adminChoice != 4);
}

// -------------------- END OF FUNCTION: adminDashboard() --------------------


// ============================================================
// FUNCTION: viewAllAccounts()
// PURPOSE: Displays all registered bank accounts in a table
// ============================================================

void viewAllAccounts() {

    setColor(11);
    printf("\n\n\t\t=================== VIEW ALL ACCOUNTS ===================\n");
    setColor(7);

    int accountCount = 0;
    
    // Open the account file in binary read mode
    FILE *fptr = fopen("account.dat", "rb");

    if (fptr == NULL) {
        printf("\n\nNo accounts exist in database yet.\n");
        pressEnterToContinue("Admin Dashboard");
        printLogo();
        adminDashboardMenu();
        return;
    }

    struct Account account;

    // Check whether the file contains at least one account
    if (fread(&account, sizeof(account), 1, fptr) != 1) {

        printf("\n\nNo accounts exist in database yet.\n");

        fclose(fptr);

        pressEnterToContinue("Admin Dashboard");
        printLogo();
        adminDashboardMenu();

        return;
    }

    // Display the table headings
    setColor(11);
    printf("\n\t  %-12s |  %-20s |  %-20s |  %-14s\n", "Account No.", "Holder Name", "Phone No.", "Balance (PKR)");
    setColor(7);

    printf("\t----------------------------------------------------------------------------------\n\n");

    // Display every account record and count registered accounts
    do {
        accountCount++;

        printf("\t  %-12d |  %-20s |  %-20s |  %-14d\n",
            account.accountNumber, account.full_name,
            account.phone, account.balance);

    } while (fread(&account, sizeof(account), 1, fptr) == 1);

    fclose(fptr);

    // Display the total number of registered accounts
    setColor(8);
    printf("\n\t----------------------------------------------------------------------------------\n");
    setColor(7);
    printf("\t  Total Registered Accounts: %d\n", accountCount);
    setColor(8);
    printf("\t----------------------------------------------------------------------------------\n");
    setColor(7);

    pressEnterToContinue("Admin Dashboard");
    printLogo();
    adminDashboardMenu();

    return;
}

// -------------------- END OF FUNCTION: viewAllAccounts() --------------------


// ============================================================
// FUNCTION: bankBalanceSummary()
// PURPOSE: Calculates and displays the total, highest, lowest,
//          and average account balances
// ============================================================

void bankBalanceSummary () {

    setColor(11);
    printf("\n\n\t\t=================== ACCOUNTS BALANCE SUMMARY ===================\n");
    setColor(7);

    // Array to store account balances
    int balance[100];

    int accountCount = 0;
    int totalBalance = 0;
    int found = 0;
    
    // Open the account file in binary read mode
    FILE *fptr = fopen("account.dat", "rb");

    if (fptr == NULL) {
        printf("\nNo accounts found in the database.\n");
        pressEnterToContinue("Admin Dashboard");
        printLogo();
        adminDashboardMenu();
        return;
    }

    struct Account account;

    // Read account records and store their balances in the array
    while(fread(&account, sizeof(account), 1, fptr) == 1) {

        found = 1;

        balance[accountCount] = account.balance;
        accountCount++;
    }

    // Check whether at least one account exists
    if (!found) {

        printf("\n\nNo accounts found in the database.\n");

        fclose(fptr);

        pressEnterToContinue("Admin Dashboard");
        printLogo();
        adminDashboardMenu();

        return;
    }

    fclose(fptr);

    // Initially assume the first balance is both highest and lowest
    int highestBalance = balance[0];
    int lowestBalance = balance[0];

    int i;

    // Calculate total, highest, and lowest balances
    for (i = 0; i < accountCount; i++) {

        totalBalance += balance[i];

        if (balance[i] > highestBalance) {
            highestBalance = balance[i];
        }

        if (balance[i] < lowestBalance) {
            lowestBalance = balance[i];
        }
    }

    // Calculate average balance using type casting
    float averageBalance = (float)totalBalance/accountCount;
    
    // Display the calculated summary
    setColor(8);
    printf("\n\t----------------------------------------------------------------------------------\n");
    setColor(7);

    printf("\n\t  Total Accounts %59d\n", accountCount);
    printf("\n\t  Total Bank Balance %52d PKR\n", totalBalance);
    printf("\n\t  Highest Balance %55d PKR\n", highestBalance);
    printf("\n\t  Lowest Balance %56d PKR\n", lowestBalance);
    printf("\n\t  Average Balance Of All Accounts %39.2f PKR\n", averageBalance);

    setColor(8);
    printf("\n\t----------------------------------------------------------------------------------\n");
    setColor(7);

    pressEnterToContinue("Admin Dashboard");
    printLogo();
    adminDashboardMenu();

    return;
    
}

// -------------------- END OF FUNCTION: bankBalanceSummary() --------------------


// ============================================================
// FUNCTION: accountsSummary()
// PURPOSE: Displays each account's balance and its total number
//          of deposit and withdrawal transactions
// ============================================================

void accountsSummary() {

    setColor(11);
    printf("\n\n\t\t=================== ACCOUNTS SUMMARY ===================\n");
    setColor(7);

    // Two-dimensional array to store account information:
    // Column 0 = Account Number
    // Column 1 = Current Balance
    // Column 2 = Number of Deposits
    // Column 3 = Number of Withdrawals
    int accountData[100][4];

    int accountCount = 0;

    // Open the account file in binary read mode
    FILE *fptr = fopen("account.dat", "rb");

    if (fptr == NULL) {
        printf("\n\nNo accounts exist in database.\n");
        pressEnterToContinue("Admin Dashboard");
        printLogo();
        adminDashboardMenu();
        return;
    }

    struct Account account;
    int found = 0;

    // Read account records and store account number and balance
    while (fread(&account, sizeof(account), 1, fptr) == 1) {

        found = 1;

        accountData[accountCount][0] = account.accountNumber;
        accountData[accountCount][1] = account.balance;

        accountCount++;
    }

    fclose(fptr);

    // Check whether any account records were found
    if (!found) {

        printf("\nNo accounts found in the database.\n");

        pressEnterToContinue("Admin Dashboard");
        printLogo();
        adminDashboardMenu();

        return;
    }

    // Initialize deposit and withdrawal counters to zero
    int i;
    for (i = 0; i < accountCount; i++) {

        accountData[i][2] = 0;
        accountData[i][3] = 0;
    }

    // Open the transaction file in binary read mode
    FILE *transactionFile = fopen("transaction.dat", "rb");

    if (transactionFile == NULL) {
        setColor(12);
        printf("\nError: Unable to open transaction database file.\n");
        setColor(7);
        pressEnterToContinue("Admin Dashboard");
        printLogo();
        adminDashboardMenu();
        return;
    }

    struct Transaction transaction;

    // Read all transaction records
    while (fread(&transaction, sizeof(transaction), 1, transactionFile) == 1) {

        // Compare each transaction's account number with stored accounts
        int j;
        for (j = 0; j < accountCount; j++) {

            if (accountData[j][0] == transaction.accountNumber) {

                // Increase the deposit counter for deposit transactions
                if (strcmp(transaction.type, "Deposit") == 0) {
                    accountData[j][2]++;
                }

                // Increase the withdrawal counter for withdrawal transactions
                else if (strcmp(transaction.type, "Withdrawal") == 0) {
                    accountData[j][3]++;
                }

                // Stop searching after finding the matching account
                break;
            }
        }
    }

    fclose(transactionFile);

    // Display the account summary table
    setColor(11);
    printf("\n\t%-12s | %-15s | %-15s | %-18s\n", "Account No.", "Balance (PKR)", "Deposits", "Withdrawals");
    setColor(7);

    setColor(8);
    printf("\t--------------------------------------------------------------------------\n");
    setColor(7);

    // Display the information of every account
    int k;
    for (k = 0; k < accountCount; k++) {

        printf("\t%-12d | %-15d | %-15d | %-18d\n",
            accountData[k][0],
            accountData[k][1],
            accountData[k][2],
            accountData[k][3]);
    }

    setColor(8);
    printf("\t--------------------------------------------------------------------------\n");
    setColor(7);

    pressEnterToContinue("Admin Dashboard");
    printLogo();
    adminDashboardMenu();

    return;
}

// -------------------- END OF FUNCTION: accountsSummary() --------------------


// ============================================================
// FUNCTION: aboutBank()
// PURPOSE: Displays information about KHT Bank and its developers
// ============================================================

void aboutBank() {

    setColor(11);
    printf("\n\n\t\t=================== ABOUT KHT BANK ===================\n");
    setColor(7);

    setColor(11);
    printf("\nWelcome to K Bank!\n\n");
    setColor(7);
    printf("K Bank is a simple and user-friendly banking\n");
    printf("management system developed as a Programming\n");
    printf("Fundamentals project.\n\n");

    // Display the services provided by the banking system
    setColor(11);
    printf("My Services:\n");
    setColor(7);
    printf("  - Create a Bank Account\n");
    printf("  - Deposit and Withdraw Money\n");
    printf("  - Transfer Money\n");
    printf("  - View Transaction History\n");
    printf("  - View Account Details\n\n");

    printf("My goal is to provide a simple and convenient\n");
    printf("banking experience for my users.\n");

    // Display the names of the project developers
    setColor(11);
    printf("\nDeveloped By:\n");
    setColor(7);
    printf("  - Kinza\n");

    setColor(11);
    printf("\t\t============================================================\n");
    setColor(7);

    pressEnterToContinue("Main Menu");
    printLogo();
    mainMenu();
}

// -------------------- END OF FUNCTION: aboutBank() --------------------


// ============================================================
// FUNCTION: pressEnterToContinue()
// PURPOSE: Pauses the program until the user presses Enter
// ============================================================

void pressEnterToContinue (char str[]) {

    int ch;

    printf("\nPress enter to return to %s...", str);

    // Wait until Enter is pressed
    while ((ch = getchar()) != '\n' && ch != EOF);
}

// -------------------- END OF FUNCTION: pressEnterToContinue() --------------------


void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

// ============================================================
// FUNCTION: printLogo()
// PURPOSE: Clears the console and displays the KHT Bank logo
// ============================================================

void printLogo() {

    // Clear the console screen
    system("cls");

    // Display the KHT Bank logo
    setColor(11);
    printf("\t\t\t __   ___       ______        ___       __   __   __   __    \n");
    printf("\t\t\t|  | /  /      |   _  \\      /   \\     |  \\ |  | |  |/  /   \n");
    printf("\t\t\t|  |/  /       |  |_)  |    /  ^  \\    |   \\|  | |  '  /    \n");
    printf("\t\t\t|     |        |    _  <   /  /_\\  \\   |       | |    <     \n");
    printf("\t\t\t|  |\\  \\       |  |_)  |  /  _____  \\  |  |\\   | |  .  \\    \n");
    printf("\t\t\t|__| \\__\\      |______/  /__/     \\__\\ |__| \\__| |__|\\__\\   \n");

    printf("\n   ===========================================================================================");
    setColor(7);
}

// -------------------- END OF FUNCTION: printLogo() --------------------

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

/* =========================================================
   SMART BANKING & FINANCIAL TRANSACTION MANAGEMENT SYSTEM
   ========================================================= */

/* ===================== STRUCTURES ===================== */

typedef struct {
    int id;
    char username[30];
    unsigned long password_hash;
} User;

typedef struct {
    int account_no;
    char name[50];
    char type[20];
    float balance;
} Account;

typedef struct {
    int id;
    int account_no;
    char type[20]; // Deposit, Withdrawal, Transfer
    float amount;
    char timestamp[30];
} Transaction;

typedef struct {
    int loan_id;
    int account_no;
    float principal;
    float interest_rate;
    int years;
    float total_payable;
} Loan;

/* ===================== UTILITIES ===================== */

unsigned long hashPassword(const char *str) {
    unsigned long hash = 5381;
    int c;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + c;
    return hash;
}

void logActivity(const char *msg) {
    FILE *fp = fopen("bank_logs.txt", "a");
    if (!fp) return;
    time_t now = time(NULL);
    fprintf(fp, "%s - %s\n", ctime(&now), msg);
    fprintf(fp, "--------------------------------\n");
    fclose(fp);
}

/* ===================== AUTH ===================== */

void initializeAdmin() {
    FILE *fp = fopen("bank_users.dat", "rb");
    if (fp) { fclose(fp); return; }

    fp = fopen("bank_users.dat", "wb");
    User admin = {1, "admin", hashPassword("admin123")};
    fwrite(&admin, sizeof(User), 1, fp);
    fclose(fp);
}

int login() {
    char username[30], password[30];
    unsigned long hash;
    User u;

    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);

    hash = hashPassword(password);

    FILE *fp = fopen("bank_users.dat", "rb");
    if (!fp) return 0;

    while (fread(&u, sizeof(User), 1, fp)) {
        if (strcmp(u.username, username) == 0 && u.password_hash == hash) {
            fclose(fp);
            logActivity("Admin login successful.");
            return 1;
        }
    }

    fclose(fp);
    printf("Invalid credentials.\n");
    return 0;
}

/* ===================== ACCOUNT ===================== */

void createAccount() {
    FILE *fp = fopen("accounts.dat", "ab");
    if (!fp) return;

    Account a;
    printf("Account Number: "); scanf("%d", &a.account_no);
    printf("Account Holder Name: "); scanf(" %[^\n]", a.name);
    printf("Account Type (Savings/Current): "); scanf("%s", a.type);
    printf("Initial Balance: "); scanf("%f", &a.balance);

    fwrite(&a, sizeof(Account), 1, fp);
    fclose(fp);
    logActivity("Account created.");
}

void viewAccounts() {
    FILE *fp = fopen("accounts.dat", "rb");
    if (!fp) return;

    Account a;
    printf("\n--- Account Records ---\n");
    while (fread(&a, sizeof(Account), 1, fp)) {
        printf("Acc:%d | %s | %s | Balance:%.2f\n",
               a.account_no, a.name, a.type, a.balance);
    }
    fclose(fp);
}

/* ===================== TRANSACTION ===================== */

void deposit() {
    FILE *afp = fopen("accounts.dat", "rb+");
    FILE *tfp = fopen("transactions.dat", "ab");
    if (!afp || !tfp) return;

    int acc;
    float amount;
    Account a;

    printf("Account Number: "); scanf("%d", &acc);
    printf("Deposit Amount: "); scanf("%f", &amount);

    while (fread(&a, sizeof(Account), 1, afp)) {
        if (a.account_no == acc) {
            a.balance += amount;
            fseek(afp, -sizeof(Account), SEEK_CUR);
            fwrite(&a, sizeof(Account), 1, afp);

            Transaction t;
            t.id = rand() % 100000;
            t.account_no = acc;
            strcpy(t.type, "Deposit");
            t.amount = amount;
            strcpy(t.timestamp, ctime(&(time_t){time(NULL)}));

            fwrite(&t, sizeof(Transaction), 1, tfp);
            printf("Deposit successful.\n");
            logActivity("Deposit transaction completed.");
            break;
        }
    }

    fclose(afp);
    fclose(tfp);
}

void withdraw() {
    FILE *afp = fopen("accounts.dat", "rb+");
    FILE *tfp = fopen("transactions.dat", "ab");
    if (!afp || !tfp) return;

    int acc;
    float amount;
    Account a;

    printf("Account Number: "); scanf("%d", &acc);
    printf("Withdrawal Amount: "); scanf("%f", &amount);

    while (fread(&a, sizeof(Account), 1, afp)) {
        if (a.account_no == acc) {
            if (a.balance >= amount) {
                a.balance -= amount;
                fseek(afp, -sizeof(Account), SEEK_CUR);
                fwrite(&a, sizeof(Account), 1, afp);

                Transaction t;
                t.id = rand() % 100000;
                t.account_no = acc;
                strcpy(t.type, "Withdrawal");
                t.amount = amount;
                strcpy(t.timestamp, ctime(&(time_t){time(NULL)}));

                fwrite(&t, sizeof(Transaction), 1, tfp);
                printf("Withdrawal successful.\n");
                logActivity("Withdrawal transaction completed.");
            } else {
                printf("Insufficient balance.\n");
            }
            break;
        }
    }

    fclose(afp);
    fclose(tfp);
}

/* ===================== LOAN ===================== */

void applyLoan() {
    FILE *fp = fopen("loans.dat", "ab");
    if (!fp) return;

    Loan l;
    printf("Loan ID: "); scanf("%d", &l.loan_id);
    printf("Account Number: "); scanf("%d", &l.account_no);
    printf("Principal Amount: "); scanf("%f", &l.principal);
    printf("Interest Rate (%%): "); scanf("%f", &l.interest_rate);
    printf("Years: "); scanf("%d", &l.years);

    l.total_payable = l.principal * pow((1 + l.interest_rate / 100), l.years);

    fwrite(&l, sizeof(Loan), 1, fp);
    fclose(fp);

    printf("Total Payable after %d years: %.2f\n", l.years, l.total_payable);
    logActivity("Loan processed.");
}

/* ===================== ANALYTICS ===================== */

void transactionAnalytics() {
    FILE *fp = fopen("transactions.dat", "rb");
    if (!fp) return;

    Transaction t;
    float arr[500];
    int n = 0;

    while (fread(&t, sizeof(Transaction), 1, fp) && n < 500) {
        arr[n++] = t.amount;
    }
    fclose(fp);

    if (n == 0) {
        printf("No transaction data.\n");
        return;
    }

    float sum = 0;
    for (int i = 0; i < n; i++) sum += arr[i];
    float mean = sum / n;

    float variance = 0;
    for (int i = 0; i < n; i++)
        variance += pow(arr[i] - mean, 2);
    variance /= n;

    float std = sqrt(variance);

    printf("\n--- Transaction Analytics ---\n");
    printf("Total Transactions: %d\n", n);
    printf("Average Amount: %.2f\n", mean);
    printf("Variance: %.2f\n", variance);
    printf("Standard Deviation: %.2f\n", std);

    logActivity("Transaction analytics generated.");
}

/* ===================== MAIN ===================== */

int main() {
    initializeAdmin();

    printf("=== SMART BANKING SYSTEM ===\n");

    if (!login()) return 0;

    int choice;

    while (1) {
        printf("\n1.Create Account\n");
        printf("2.View Accounts\n");
        printf("3.Deposit\n");
        printf("4.Withdraw\n");
        printf("5.Apply Loan\n");
        printf("6.Transaction Analytics\n");
        printf("7.Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createAccount(); break;
            case 2: viewAccounts(); break;
            case 3: deposit(); break;
            case 4: withdraw(); break;
            case 5: applyLoan(); break;
            case 6: transactionAnalytics(); break;
            case 7:
                logActivity("System exited.");
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}
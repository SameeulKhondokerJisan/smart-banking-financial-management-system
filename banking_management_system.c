#include <stdio.h>
#include <limits.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>


/* ===================== INPUT HELPERS ===================== */
/* Every read takes one whole line, so a wrong entry cannot leave text behind for the next prompt.
   A line longer than the field is refused and asked for again, never cut short and saved.
   Windows line endings (\r\n) are accepted. At the end of input (Ctrl+D, or a closed pipe)
   the program exits instead of looping. */

static void read_line(char *buf, size_t size) {
    for (;;) {
        if (!fgets(buf, (int)size, stdin)) {
            printf("\n");
            exit(EXIT_SUCCESS);
        }
        size_t len = strcspn(buf, "\n");
        int too_long = 0;
        if (buf[len] == '\n') {
            buf[len] = '\0';
        } else {
            /* The buffer filled up: the line fits only if its end comes next. */
            int c = getchar();
            if (c == '\r') {
                c = getchar();
            }
            if (c != '\n' && c != EOF) {
                too_long = 1;
                while ((c = getchar()) != '\n' && c != EOF) {
                }
            }
        }
        len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\r') {
            buf[len - 1] = '\0';
        }
        if (!too_long) {
            return;
        }
        printf("Too long (at most %lu characters). Try again: ", (unsigned long)(size - 1));
    }
}

static void read_int(int *out) {
    char buf[64];
    for (;;) {
        char *end;
        read_line(buf, sizeof(buf));
        errno = 0;
        long v = strtol(buf, &end, 10);
        while (*end == ' ' || *end == '\t') end++;
        if (end != buf && *end == '\0' && errno == 0 && v >= INT_MIN && v <= INT_MAX) {
            *out = (int)v;
            return;
        }
        printf("Please enter a whole number: ");
    }
}

static void read_float(float *out) {
    char buf[64];
    for (;;) {
        char *end;
        read_line(buf, sizeof(buf));
        errno = 0;
        float v = strtof(buf, &end);
        while (*end == ' ' || *end == '\t') end++;
        if (end != buf && *end == '\0' && errno == 0) {
            *out = v;
            return;
        }
        printf("Please enter a number: ");
    }
}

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

void initializeAdmin(void) {
    FILE *fp = fopen("bank_users.dat", "rb");
    if (fp) { fclose(fp); return; }

    fp = fopen("bank_users.dat", "wb");

    if (!fp) {

        perror("Cannot create bank_users.dat");

        exit(EXIT_FAILURE);

    }
    User admin = {1, "admin", hashPassword("admin123")};
    fwrite(&admin, sizeof(User), 1, fp);
    fclose(fp);
}

int login(void) {
    char username[30], password[30];
    unsigned long hash;
    User u;

    printf("Username: ");
    read_line(username, sizeof(username));
    printf("Password: ");
    read_line(password, sizeof(password));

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

void createAccount(void) {
    FILE *fp = fopen("accounts.dat", "ab");
    if (!fp) return;

    Account a;
    printf("Account Number: "); read_int(&a.account_no);
    printf("Account Holder Name: "); read_line(a.name, sizeof(a.name));
    printf("Account Type (Savings/Current): "); read_line(a.type, sizeof(a.type));
    printf("Initial Balance: "); read_float(&a.balance);

    fwrite(&a, sizeof(Account), 1, fp);
    fclose(fp);
    logActivity("Account created.");
}

void viewAccounts(void) {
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

void deposit(void) {
    FILE *afp = fopen("accounts.dat", "rb+");
    FILE *tfp = fopen("transactions.dat", "ab");
    if (!afp || !tfp) {
        if (afp) fclose(afp);
        if (tfp) fclose(tfp);
        printf("Could not open the data files.\n");
        return;
    }

    int acc;
    float amount;
    Account a;

    printf("Account Number: "); read_int(&acc);
    printf("Deposit Amount: "); read_float(&amount);

    while (fread(&a, sizeof(Account), 1, afp)) {
        if (a.account_no == acc) {
            a.balance += amount;
            fseek(afp, -sizeof(Account), SEEK_CUR);
            fwrite(&a, sizeof(Account), 1, afp);

            Transaction t;
            t.id = rand() % 100000;
            t.account_no = acc;
            snprintf(t.type, sizeof(t.type), "%s", "Deposit");
            t.amount = amount;
            snprintf(t.timestamp, sizeof(t.timestamp), "%s", ctime(&(time_t){time(NULL)}));

            fwrite(&t, sizeof(Transaction), 1, tfp);
            printf("Deposit successful.\n");
            logActivity("Deposit transaction completed.");
            break;
        }
    }

    fclose(afp);
    fclose(tfp);
}

void withdraw(void) {
    FILE *afp = fopen("accounts.dat", "rb+");
    FILE *tfp = fopen("transactions.dat", "ab");
    if (!afp || !tfp) {
        if (afp) fclose(afp);
        if (tfp) fclose(tfp);
        printf("Could not open the data files.\n");
        return;
    }

    int acc;
    float amount;
    Account a;

    printf("Account Number: "); read_int(&acc);
    printf("Withdrawal Amount: "); read_float(&amount);

    while (fread(&a, sizeof(Account), 1, afp)) {
        if (a.account_no == acc) {
            if (a.balance >= amount) {
                a.balance -= amount;
                fseek(afp, -sizeof(Account), SEEK_CUR);
                fwrite(&a, sizeof(Account), 1, afp);

                Transaction t;
                t.id = rand() % 100000;
                t.account_no = acc;
                snprintf(t.type, sizeof(t.type), "%s", "Withdrawal");
                t.amount = amount;
                snprintf(t.timestamp, sizeof(t.timestamp), "%s", ctime(&(time_t){time(NULL)}));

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

void applyLoan(void) {
    FILE *fp = fopen("loans.dat", "ab");
    if (!fp) return;

    Loan l;
    printf("Loan ID: "); read_int(&l.loan_id);
    printf("Account Number: "); read_int(&l.account_no);
    printf("Principal Amount: "); read_float(&l.principal);
    printf("Interest Rate (%%): "); read_float(&l.interest_rate);
    printf("Years: "); read_int(&l.years);

    l.total_payable = l.principal * pow((1 + l.interest_rate / 100), l.years);

    fwrite(&l, sizeof(Loan), 1, fp);
    fclose(fp);

    printf("Total Payable after %d years: %.2f\n", l.years, l.total_payable);
    logActivity("Loan processed.");
}

/* ===================== ANALYTICS ===================== */

void transactionAnalytics(void) {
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

int main(void) {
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
        read_int(&choice);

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

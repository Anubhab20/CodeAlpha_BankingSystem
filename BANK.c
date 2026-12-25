#include <stdio.h>
#include <string.h>

#define FILE_NAME "account.txt"

struct b_acc 
{
    int accNo;
    char name[50];
    float deposited_amt;
    float with_amt;
    float rem_amt;
};

void saveToFile(struct b_acc s) 
{
    FILE *fp = fopen(FILE_NAME, "w");
    if (fp == NULL) 
    {
        printf("Error saving data to file!\n");
        return;
    }
    fprintf(fp, "%d\n%s\n%.2f\n%.2f\n%.2f\n", 
            s.accNo, s.name, s.deposited_amt, s.with_amt, s.rem_amt);
    fclose(fp);
}

int loadFromFile(struct b_acc *s) 
{
    FILE *fp = fopen(FILE_NAME, "r");
    if (fp == NULL)
    {
        return 0; 
    }
    int ok = (fscanf(fp, "%d\n%49s\n%f\n%f\n%f", 
                     &s->accNo, s->name, &s->deposited_amt, 
                     &s->with_amt, &s->rem_amt) == 5);
    fclose(fp);
    return ok;
}

struct b_acc createAccount() 
{
    
    struct b_acc s;
    
    printf("\n--- Create Bank Account ---\n");
    printf("Enter account number: ");
    scanf("%d", &s.accNo);
    
    printf("Enter account holder name: ");
    scanf("%s", s.name);
    
    printf("Enter initial deposit amount (Rs): ");
    scanf("%f", &s.deposited_amt);
    
    s.rem_amt = s.deposited_amt;
    s.with_amt= 0.0f;
    
    printf("Account successfully created!\n");
    return s; 
}

struct b_acc handleDeposit(struct b_acc s) 
{
    printf("\n--- Deposit Money ---\n");
    printf("Current Balance: Rs %.2f\n", s.rem_amt);
    printf("Enter amount to be Deposit (Rs): ");
    scanf("%f", &s.deposited_amt);
    s.rem_amt += s.deposited_amt;
    printf("Deposit successful! New Balance: Rs %.2f\n", s.rem_amt);
    return s;
}

struct b_acc handleWithdrawal(struct b_acc s) 
{
    printf("\n--- Withdraw Money ---\n");
    printf("Current Balance: Rs %.2f\n", s.rem_amt);
    printf("Enter amount to be withdrawn (Rs): ");
    scanf("%f", &s.with_amt);
    
    if (s.with_amt > s.rem_amt) 
    {
        printf("Request declined: Insufficient balance!\n");
        s.with_amt = 0.0f;
    } 
    else 
    {
        s.rem_amt = s.rem_amt - s.with_amt;
        printf("Withdrawal successful! Remaining Balance: Rs %.2f\n", s.rem_amt);
    }
    return s;
}

void display(struct b_acc s) 
{
    printf("\n========================================\n");
    printf("          BANK ACCOUNT SUMMARY          \n");
    printf("========================================\n");
    printf("Name           : %s\n", s.name);
    printf("Account No     : %d\n", s.accNo);
    printf("Amt Deposited  : Rs %.2f\n", s.deposited_amt);
    printf("Amt Withdrawn  : Rs %.2f\n", s.with_amt);
    printf("Current Balance: Rs %.2f\n", s.rem_amt);
    printf("========================================\n");
}

int main() 
{
    struct b_acc myAccount;
    int accountCreated = 0;
    int choice;

    do 
    {
        printf("\n=== Bank Management System ===\n");
        printf("1. Create Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Display Account Details\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) 
        {
            case 1:
                myAccount = createAccount();
                accountCreated = 1;
                break;
            case 2:
                if(!accountCreated)
                {
                    printf("Please create an account first!\n");
                }
                else
                {
                    myAccount = handleDeposit(myAccount);
                }
                break;
            case 3:
                if (!accountCreated) 
                {
                    printf("Please create an account first!\n");
                } 
                else 
                {
                    myAccount = handleWithdrawal(myAccount);
                }
                break;
            case 4:
                if (!accountCreated) 
                {
                    printf("Please create an account first!\n");
                } 
                else 
                {
                    display(myAccount);
                }
                break;
            case 5:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice! Try again.\n");
        }
    } while(choice != 5);

    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "account.h"

#define MAX_HISTORY 100

struct Account {
    char name[50];
    char email[100];
    char password[64];
    float balance;
    float transaction_stack[MAX_HISTORY];
    int top; 
};

Account* create_account(const char* name, const char* email, const char* password) {
    Account* new_acc = (Account*)malloc(sizeof(Account));
    if (new_acc != NULL) {
        strncpy(new_acc->name, name, 49);
        strncpy(new_acc->email, email, 99);
        strncpy(new_acc->password, password, 63);
        new_acc->balance = 0.0f;
        new_acc->top = -1; 
    }
    return new_acc;
}

void destroy_account(Account* account) {
    if (account != NULL) {
        free(account);
    }
}

void push_transaction(Account* account, float amount) {
    if (account->top < MAX_HISTORY - 1) {
        account->top++;
        account->transaction_stack[account->top] = amount;
    }
}

void deposit(Account* account, float amount) {
    if (amount > 0) {
        account->balance += amount;
        push_transaction(account, amount); 
    }
}

int withdraw(Account* account, float amount) {
    if (amount > 0 && account->balance >= amount) {
        account->balance -= amount;
        push_transaction(account, -amount); 
        return 1; 
    }
    return 0; 
}

void print_transaction_history(Account* account) {
    printf("\n--- %s Icin Islem Gecmisi ---\n", account->name);
    if (account->top == -1) {
        printf("Henuz islem yapilmadi.\n");
        return;
    }
    for (int i = account->top; i >= 0; i--) {
        float val = account->transaction_stack[i];
        if (val > 0) printf("Para Yatirma: +%.2f TL\n", val);
        else printf("Para Cekme/Transfer: %.2f TL\n", val);
    }
    printf("----------------------------------\n");
}

const char* get_email(Account* account) { return account->email; }
const char* get_name(Account* account) { return account->name; }
float get_balance(Account* account) { return account->balance; }
const char* get_password(Account* account) { return account->password; }
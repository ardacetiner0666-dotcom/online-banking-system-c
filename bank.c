#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bank.h"

typedef struct Node {
    Account* account;
    struct Node* next;
} Node;

struct Bank {
    Node* head; 
    int total_accounts;
};

Bank* create_bank() {
    Bank* new_bank = (Bank*)malloc(sizeof(Bank));
    if (new_bank != NULL) {
        new_bank->head = NULL;
        new_bank->total_accounts = 0;
    }
    return new_bank;
}

void destroy_bank(Bank* bank) {
    if (bank == NULL) return;
    
    Node* current = bank->head;
    Node* next_node;
    
    while (current != NULL) {
        next_node = current->next;
        destroy_account(current->account);
        free(current);
        current = next_node;
    }
    free(bank);
}

void add_account(Bank* bank, Account* account) {
    if (bank == NULL || account == NULL) return;
    
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->account = account;
    
    new_node->next = bank->head;
    bank->head = new_node;
    bank->total_accounts++;
}

Account* search_account(Bank* bank, const char* email) {
    if (bank == NULL || email == NULL) return NULL;
    
    Node* current = bank->head;
    while (current != NULL) {
        if (strcmp(get_email(current->account), email) == 0) {
            return current->account; 
        }
        current = current->next;
    }
    return NULL; 
}

int transfer_money(Bank* bank, const char* from_email, const char* to_email, float amount) {
    Account* sender = search_account(bank, from_email);
    Account* receiver = search_account(bank, to_email);
    
    if (sender == NULL || receiver == NULL || amount <= 0) {
        return 0; 
    }
    
    if (withdraw(sender, amount)) {
        deposit(receiver, amount);
        return 1; 
    }
    return 0; 
}

void save_bank_data(Bank* bank, const char* filename) {
    if (bank == NULL) return;

    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("=> Hata: Veri dosyasi olusturulamadi!\n");
        return;
    }

    Node* current = bank->head;
    while (current != NULL) {
        Account* acc = current->account;
        fprintf(file, "%s,%s,%s,%.2f\n", 
                get_email(acc), get_password(acc), get_name(acc), get_balance(acc));
        current = current->next;
    }

    fclose(file);
    printf("=> Banka verileri '%s' dosyasina basariyla kaydedildi.\n", filename);
}

void load_bank_data(Bank* bank, const char* filename) {
    if (bank == NULL) return;

    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("=> Bilgi: Daha once kaydedilmis veri dosyasi bulunamadi. Yeni sistem baslatiliyor.\n");
        return;
    }

    char email[100], password[64], name[50];
    float balance;

    while (fscanf(file, "%[^,],%[^,],%[^,],%f\n", email, password, name, &balance) != EOF) {
        Account* new_acc = create_account(name, email, password);
        if (new_acc != NULL) {
            deposit(new_acc, balance); 
            add_account(bank, new_acc);
        }
    }

    fclose(file);
    printf("=> Banka verileri '%s' dosyasindan basariyla yuklendi.\n", filename);
}
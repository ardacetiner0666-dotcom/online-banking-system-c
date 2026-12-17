#ifndef ACCOUNT_H
#define ACCOUNT_H

// Opaque Pointer: Struct'ın içi burada yok! (Kapsülleme kuralı)
typedef struct Account Account;

// Hesap Oluşturma ve Yok Etme
Account* create_account(const char* name, const char* email, const char* password);
void destroy_account(Account* account);

// Temel İşlevler 
void deposit(Account* account, float amount);
int withdraw(Account* account, float amount);
void print_transaction_history(Account* account);

// Getter fonksiyonları 
const char* get_email(Account* account);
const char* get_name(Account* account);
float get_balance(Account* account);
const char* get_password(Account* account); // EKSİK OLAN SATIR BUYDU

#endif
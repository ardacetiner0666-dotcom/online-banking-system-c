#ifndef BANK_H
#define BANK_H

#include "account.h"

// Opaque Pointer
typedef struct Bank Bank;

// Banka Oluşturma ve Yok Etme
Bank* create_bank();
void destroy_bank(Bank* bank);

// Banka İşlevleri
void add_account(Bank* bank, Account* account);
void remove_account(Bank* bank, const char* email);
Account* search_account(Bank* bank, const char* email);
int transfer_money(Bank* bank, const char* from_email, const char* to_email, float amount);

// Verileri Dosyaya Kaydetme/Yükleme (Ekstra işlevsellik)
void save_bank_data(Bank* bank, const char* filename);
void load_bank_data(Bank* bank, const char* filename);

#endif
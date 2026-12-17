#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "bank.h"
#include "account.h"

// --- YARDIMCI FONKSİYONLAR ---

void read_line(const char *prompt, char *buf, int size) {
    printf("%s", prompt);
    fflush(stdout);
    fgets(buf, size, stdin);
    buf[strcspn(buf, "\n")] = '\0';
}

void to_lower(char *str) {
    for (int i = 0; str[i]; i++)
        str[i] = tolower(str[i]);
}

int is_gmail(const char *email) {
    const char *suffix = "@gmail.com";
    int email_len  = strlen(email);
    int suffix_len = strlen(suffix);
    if (email_len <= suffix_len) return 0;
    return strcmp(email + email_len - suffix_len, suffix) == 0;
}

const char *validate_password(const char *password) {
    int len = strlen(password);
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;
    const char *specials = "!@#$%^&*";

    if (len < 8) return "Hata: Sifre en az 8 karakter olmalidir.";

    for (int i = 0; i < len; i++) {
        if (isupper(password[i]))          has_upper   = 1;
        if (islower(password[i]))          has_lower   = 1;
        if (isdigit(password[i]))          has_digit   = 1;
        if (strchr(specials, password[i])) has_special = 1;
    }

    if (!has_upper)   return "Hata: En az bir buyuk harf icermelidir.";
    if (!has_lower)   return "Hata: En az bir kucuk harf icermelidir.";
    if (!has_digit)   return "Hata: En az bir rakam icermelidir.";
    if (!has_special) return "Hata: En az bir ozel karakter icermelidir (!@#$%^&*).";

    return NULL;
}


// --- MÜŞTERİ PANELİ ---
void musteri_paneli(Bank* bank, Account* aktif_hesap) {
    char secim_str[10], miktar_str[20], alici_email[100];
    int secim;
    float miktar;

    while (1) {
        printf("\n==================================\n");
        printf("Hos geldin, %s | Bakiye: %.2f TL\n", get_name(aktif_hesap), get_balance(aktif_hesap));
        printf("==================================\n");
        printf("1. Para Yatir\n");
        printf("2. Para Cek\n");
        printf("3. Para Transferi\n");
        printf("4. Islem Gecmisini Gor\n");
        printf("5. Cikis Yap (Ana Menuye Don)\n");
        
        read_line("Seciminiz (1-5): ", secim_str, 10);
        secim = atoi(secim_str);

        switch (secim) {
            case 1:
                read_line("Yatirilacak miktar: ", miktar_str, 20);
                miktar = atof(miktar_str);
                deposit(aktif_hesap, miktar);
                printf("=> Islem basarili! Yeni bakiye: %.2f TL\n", get_balance(aktif_hesap));
                break;
            case 2:
                read_line("Cekilecek miktar: ", miktar_str, 20);
                miktar = atof(miktar_str);
                if (withdraw(aktif_hesap, miktar)) {
                    printf("=> Islem basarili! Yeni bakiye: %.2f TL\n", get_balance(aktif_hesap));
                } else {
                    printf("=> Hata: Yetersiz bakiye veya gecersiz miktar!\n");
                }
                break;
            case 3:
                read_line("Alicinin E-posta adresi: ", alici_email, 100);
                to_lower(alici_email);
                
                if (strcmp(get_email(aktif_hesap), alici_email) == 0) {
                    printf("=> Hata: Kendinize para transferi yapamazsiniz!\n");
                    break;
                }
                
                read_line("Transfer edilecek miktar: ", miktar_str, 20);
                miktar = atof(miktar_str);
                
                if (transfer_money(bank, get_email(aktif_hesap), alici_email, miktar)) {
                    printf("=> %s adresine %.2f TL transfer edildi.\n", alici_email, miktar);
                } else {
                    printf("=> Hata: Alici bulunamadi veya yetersiz bakiye!\n");
                }
                break;
            case 4:
                print_transaction_history(aktif_hesap);
                break;
            case 5:
                printf("=> Ana menuye donuluyor...\n");
                return;
            default:
                printf("=> Hata: Gecersiz secim!\n");
        }
    }
}

// --- ANA MENÜ ---
int main() {
    Bank* benim_bankam = create_bank();
    load_bank_data(benim_bankam, "kullanicilar.txt");
    
    char secim_str[10], ad[50], email[100], sifre[64];
    int secim;
    const char *sifre_hatasi;

    while (1) {
        printf("\n=== C BANKASI MODULER SISTEM ===\n");
        printf("1. Yeni Hesap Olustur\n");
        printf("2. Giris Yap\n");
        printf("3. Sistemi Kapat ve Kaydet\n"); 
        
        read_line("Seciminiz (1-3): ", secim_str, 10);
        secim = atoi(secim_str);

        if (secim == 1) {
            printf("\n--- HESAP OLUSTUR ---\n");
            read_line("Ad Soyad: ", ad, 50);
            
            // Gmail kontrolü
            while (1) {
                read_line("E-posta: ", email, 100);
                to_lower(email);
                
                if (!is_gmail(email)) {
                    printf("=> Hata: Sadece @gmail.com adresleri kabul edilmektedir.\n");
                    continue;
                }
                if (search_account(benim_bankam, email) != NULL) {
                     printf("=> Hata: Bu e-posta zaten kullanimda!\n");
                     continue;
                }
                break; // E-posta geçerli
            }
            
            // Şifre kural kontrolü
            while (1) {
                read_line("Sifre: ", sifre, 64);
                sifre_hatasi = validate_password(sifre);
                if (sifre_hatasi == NULL) break;
                printf("=> %s\n", sifre_hatasi);
            }
            
            Account* yeni_hesap = create_account(ad, email, sifre);
            deposit(yeni_hesap, 1000.0); // Başlangıç bonusu
            add_account(benim_bankam, yeni_hesap);
            
            printf("=> Hesap basariyla olusturuldu! (Baslangic Bakiyesi: 1000 TL)\n");
            
        } else if (secim == 2) {
            printf("\n--- GIRIS YAP ---\n");
            read_line("E-posta: ", email, 100);
            to_lower(email);
            read_line("Sifre: ", sifre, 64); 
            
            Account* hesap = search_account(benim_bankam, email);
            
            if (hesap != NULL && strcmp(get_password(hesap), sifre) == 0) {
                musteri_paneli(benim_bankam, hesap);
            } else {
                printf("=> Hata: E-posta veya sifre yanlis!\n");
            }
            
        } else if (secim == 3) {
            printf("\n=> Sistem kapatiliyor...\n");
            save_bank_data(benim_bankam, "kullanicilar.txt");
            destroy_bank(benim_bankam);
            break;
            
        } else {
            printf("=> Hata: Gecersiz secim!\n");
        }
    }

    return 0;
}
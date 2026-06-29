#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ILAC_SAYISI 100
#define ILAC_ADI_MAX_LENGTH 50

// Ilaç veri yapisi
typedef struct {
    char adi[ILAC_ADI_MAX_LENGTH];
    int adet;
    float fiyat;
} Ilac;

// Eczaneye ilaç eklemek için global bir dizi
Ilac eczaneIlaclari[MAX_ILAC_SAYISI];
int toplamIlacSayisi = 0;

// Ilaç adi dizisi
const char* ilacAdlari[] = {
    "Parol", "Aspirin", "Coldrex", "Aferin", "Fluimucil", 
    "Bactrim", "Nurofen", "Mucoral", "Vicks", "Panadol", 
    "Xarelto", "Zyrtec", "Efferalgan", "Antistax", "Daflon", 
    "Brahmi", "Allegra", "Ferrogradumet", "Vitamin C", "Paracetamol", 
    "Omeprazol", "Amoksisilin", "Loratadin", "Ranitidin", "Calpol", 
    "Ventolin", "Dizzyfix", "Miramistin", "Motrin", "Oximetazolin", "Alergen"
};

// Ilaç fiyatlarini rastgele atama (5 TL ile 100 TL arasinda)
float rastgeleFiyat() {
    return (rand() % 96 + 5) + (rand() % 100) / 100.0; // 5.00 ile 100.00 arasinda fiyat
}

// Kullaniciya ilaç seçtirip ekleme yapan fonksiyon
void ilacSecVeEkle() {
    if (toplamIlacSayisi >= MAX_ILAC_SAYISI) {
        printf("Eczanede yer kalmadi!\n");
        return;
    }

    printf("\nMevcut Ilaçlar:\n");
    for (int i = 0; i < 30; i++) {
        printf("%d. %s\n", i + 1, ilacAdlari[i]);
    }

    int secim;
    printf("Lütfen eklemek istediginiz ilacin numarasini seçin (1-30): ");
    scanf("%d", &secim);

    if (secim < 1 || secim > 30) {
        printf("Geçersiz seçim!\n");
        return;
    }

    Ilac yeniIlac;
    strcpy(yeniIlac.adi, ilacAdlari[secim - 1]);
    yeniIlac.fiyat = rastgeleFiyat();
    yeniIlac.adet = rand() % 101 + 1;  // Rastgele 1 ile 100 arasinda adet

    eczaneIlaclari[toplamIlacSayisi] = yeniIlac;
    toplamIlacSayisi++;

    printf("%s adli ilaç basariyla eklendi. Fiyat: %.2f TL, Adet: %d\n", yeniIlac.adi, yeniIlac.fiyat, yeniIlac.adet);
}

// Ilaçlari listeleme fonksiyonu
void ilaclariListele() {
    if (toplamIlacSayisi == 0) {
        printf("Eczanede hiç ilaç bulunmamaktadir.\n");
        return;
    }

    printf("\nEczanedeki Ilaçlar:\n");
    printf("Adi\	adet\	Fiyat\n");
    printf("-----------------------------\n");

    for (int i = 0; i < toplamIlacSayisi; i++) {
        printf("%s\t%d\t%.2f\n", eczaneIlaclari[i].adi, eczaneIlaclari[i].adet, eczaneIlaclari[i].fiyat);
    }
}

// Ana menü fonksiyonu
void menu() {
    int secim;

    do {
        printf("\nEczane Otomasyon Sistemi\n");
        printf("1. Ilac Sec ve Ekle\n");
        printf("2. Ilaclari Listele\n");
        printf("3. Cik\n");
        printf("Seciminizi yapin: ");
        scanf("%d", &secim);

        switch (secim) {
            case 1:
                ilacSecVeEkle();
                break;
            case 2:
                ilaclariListele();
                break;
            case 3:
                printf("Çikiliyor...\n");
                break;
            default:
                printf("Geçersiz seçim! Tekrar deneyin.\n");
        }
    } while (secim != 3);
}

int main() {
    // Rastgele sayi üretimi için seed
    srand(time(0));

    // Program baslatildiginda liste gösterilmiyor

    menu();
    return 0;
}


/*
 * @file Proje.c
 * @description Proje fonksiyonlarının gövdelerinin bulunduğu dosya
 * @assignment Birinci proje ödevi
 * @date 29.11.2023
 * @author Osman Talha Uzmez - osmantalha.uzmez@stu.fsm.edu.tr
 */

#include "Proje.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// 1. İlgili değerleri alıp bir Ders struct döndüren fonk.
Ders createDers(char *dersAdi, unsigned short int kredi, unsigned short int puan)
{
    Ders yeniDers;
    yeniDers.dersAdi = strdup(dersAdi);
    yeniDers.kredi = kredi;
    yeniDers.puan = puan;
    return yeniDers;
}

float calculateGeneralAverage(unsigned short int *notlar, int notSayisi)
{
    float toplam = 0;

    for (int i = 0; i < notSayisi; i++)
    {
        toplam += notlar[i];
    }

    return toplam / notSayisi;
}

// 2. İlgili değerleri alıp bir Ogrenci struct döndüren fonk.
Ogrenci createOgrenci(char *ogrAdi, char *ogrSoyAdi, char *bolumu, Ders *aldigiDersler, int dersSayisi, float ortalama)
{
    Ogrenci yeniOgrenci;
    yeniOgrenci.ogrAdi = strdup(ogrAdi);
    yeniOgrenci.ogrSoyAdi = strdup(ogrSoyAdi);
    yeniOgrenci.bolumu = strdup(bolumu);
    yeniOgrenci.dersSayisi = dersSayisi;
    yeniOgrenci.ortalama = ortalama; // Hesaplanan genel ortalama

    yeniOgrenci.aldigiDersler = (Ders *)malloc(sizeof(Ders) * dersSayisi);
    for (int i = 0; i < dersSayisi; i++)
    {
        yeniOgrenci.aldigiDersler[i] = aldigiDersler[i];
    }

    return yeniOgrenci;
}

// 3. Parametre olarak Ogrenci türünden değişken alıp bilgilerini yazdıran fonks.
void printOgrenciInfo(Ogrenci *ogrenci)
{
    printf("Ogrenci Adi: %s\n", ogrenci->ogrAdi);
    printf("Ogrenci Soyadi: %s\n", ogrenci->ogrSoyAdi);
    printf("Bolumu: %s\n", ogrenci->bolumu);
    printf("Ortalama: %.2f\n", ogrenci->ortalama);
    printf("Aldigi Ders Sayisi: %d\n", ogrenci->dersSayisi);
    printf("Aldigi Dersler:\n");
    for (int i = 0; i < ogrenci->dersSayisi; i++)
    {
        printf("Ders %d: %s, Kredi: %hu, Puan: %hu\n", i + 1,
               ogrenci->aldigiDersler[i].dersAdi,
               ogrenci->aldigiDersler[i].kredi,
               ogrenci->aldigiDersler[i].puan);
    }
}

// 4. Parametre olarak Ogrenci türünden dinamik bir dizi alıp bilgilerini yazdıran fonk.
void printOgrenciDizisi(Ogrenci *ogrenciler, int ogrenciSayisi)
{
    for (int i = 0; i < ogrenciSayisi; i++)
    {
        printf("--- Ogrenci %d ---\n", i + 1);
        printf("Ogrenci Adi: %s\n", ogrenciler[i].ogrAdi);
        printf("Ogrenci Soyadi: %s\n", ogrenciler[i].ogrSoyAdi);
        printf("Bolumu: %s\n", ogrenciler[i].bolumu);
        printf("Ortalama: %.2f\n", ogrenciler[i].ortalama);
        printf("Aldigi Ders Sayisi: %d\n", ogrenciler[i].dersSayisi);
        printf("Aldigi Dersler:\n");
        for (int j = 0; j < ogrenciler[i].dersSayisi; j++)
        {
            printf("Ders %d: %s, Kredi: %hu, Puan: %hu\n", j + 1,
                   ogrenciler[i].aldigiDersler[j].dersAdi,
                   ogrenciler[i].aldigiDersler[j].kredi,
                   ogrenciler[i].aldigiDersler[j].puan);
        }
        printf("\n");
    }
}

// 5. Parametre olarak aldığı dersAdi değerine göre bir dersin aritmetik ortalamasını hesaplayan fonk.
float dersOrtalamaHesapla(Ogrenci *ogrenciler, int ogrenciSayisi, char *dersAdi)
{
    float toplamPuan = 0;
    float toplamKredi = 0;
    int dersSayisi = 0;

    for (int i = 0; i < ogrenciSayisi; i++)
    {
        for (int j = 0; j < ogrenciler[i].dersSayisi; j++)
        {
            if (strcmp(ogrenciler[i].aldigiDersler[j].dersAdi, dersAdi) == 0)
            {
                toplamPuan += ogrenciler[i].aldigiDersler[j].puan * ogrenciler[i].aldigiDersler[j].kredi;
                toplamKredi += ogrenciler[i].aldigiDersler[j].kredi;
                dersSayisi++;
            }
        }
    }

    if (dersSayisi == 0)
    {
        printf("Belirtilen ders adiyla eslesen bir ders bulunamadi.\n");
        return -1;
    }

    return toplamPuan / toplamKredi;
}

// 6. Parametre olarak aldığı dersAdi değerine göre bir dersin standart sapmasını hesaplayan fonk.
float dersStandartSapmaHesapla(Ogrenci *ogrenciler, int ogrenciSayisi, char *dersAdi)
{
    float toplamPuan = 0;
    int dersNotSayisi = 0;

    // İlgili dersin puanlarını topla
    for (int i = 0; i < ogrenciSayisi; i++)
    {
        for (int j = 0; j < ogrenciler[i].dersSayisi; j++)
        {
            if (strcmp(ogrenciler[i].aldigiDersler[j].dersAdi, dersAdi) == 0)
            {
                toplamPuan += ogrenciler[i].aldigiDersler[j].puan;
                dersNotSayisi++;
            }
        }
    }

    // Dersin ortalama puanını bul
    float dersOrtalama = toplamPuan / dersNotSayisi;

    // Dersin standart sapmasını hesapla
    float toplamKareFark = 0;
    for (int i = 0; i < ogrenciSayisi; i++)
    {
        for (int j = 0; j < ogrenciler[i].dersSayisi; j++)
        {
            if (strcmp(ogrenciler[i].aldigiDersler[j].dersAdi, dersAdi) == 0)
            {
                float fark = ogrenciler[i].aldigiDersler[j].puan - dersOrtalama;
                toplamKareFark += fark * fark;
            }
        }
    }

    // Standart sapmayı hesapla
    float standartSapma = sqrt(toplamKareFark / dersNotSayisi);
    return standartSapma;
}

// 7. Parametre olarak aldığı Ders türünden iki dersin kovaryansını hesaplayan fonksiyon
float dersKovaryansHesapla(Ogrenci *ogrenciler, int ogrenciSayisi, Ders *ders1, Ders *ders2)
{
    float ortalamaDers1 = 0, ortalamaDers2 = 0, kovaryans = 0;
    float toplamDers1 = 0, toplamDers2 = 0;

    for (int i = 0; i < ogrenciSayisi; i++)
    {
        for (int j = 0; j < ogrenciler[i].dersSayisi; j++)
        {
            if (strcmp(ogrenciler[i].aldigiDersler[j].dersAdi, ders1->dersAdi) == 0)
            {
                toplamDers1 += ogrenciler[i].aldigiDersler[j].puan;
            }
            else if (strcmp(ogrenciler[i].aldigiDersler[j].dersAdi, ders2->dersAdi) == 0)
            {
                toplamDers2 += ogrenciler[i].aldigiDersler[j].puan;
            }
        }
    }

    ortalamaDers1 = toplamDers1 / ogrenciSayisi;
    ortalamaDers2 = toplamDers2 / ogrenciSayisi;

    for (int i = 0; i < ogrenciSayisi; i++)
    {
        for (int j = 0; j < ogrenciler[i].dersSayisi; j++)
        {
            if (strcmp(ogrenciler[i].aldigiDersler[j].dersAdi, ders1->dersAdi) == 0 &&
                strcmp(ogrenciler[i].aldigiDersler[j].dersAdi, ders2->dersAdi) == 0)
            {
                kovaryans += (ogrenciler[i].aldigiDersler[j].puan - ortalamaDers1) *
                             (ogrenciler[i].aldigiDersler[j].puan - ortalamaDers2);
            }
        }
    }

    return kovaryans / ogrenciSayisi;
}

// 8. Parametre olarak aldığı dersAdi değerine göre bir dersin ortalama puanından daha yüksek not almış öğrencileri listeleyen fonksiyon
void yuksekNotAlanlariListele(Ogrenci *ogrenciler, int ogrenciSayisi, char *dersAdi)
{
    float ortalamaDers = 0;
    int ogrenciSayac = 0;

    // İlgili dersin ortalama puanını hesapla
    for (int i = 0; i < ogrenciSayisi; i++)
    {
        for (int j = 0; j < ogrenciler[i].dersSayisi; j++)
        {
            if (strcmp(ogrenciler[i].aldigiDersler[j].dersAdi, dersAdi) == 0)
            {
                ortalamaDers += ogrenciler[i].aldigiDersler[j].puan;
                ogrenciSayac++;
            }
        }
    }

    if (ogrenciSayac == 0)
    {
        printf("Belirtilen ders adiyla eslesen bir ders bulunamadi.\n");
        return;
    }

    ortalamaDers /= ogrenciSayac;

    // Dersin ortalama puanından yüksek not alan öğrencileri listele
    printf("'%s' dersinin ortalama puani: %.2f\n", dersAdi, ortalamaDers);
    printf("Bu dersin ortalama puanindan yuksek not alan ogrenciler:\n");

    for (int i = 0; i < ogrenciSayisi; i++)
    {
        for (int j = 0; j < ogrenciler[i].dersSayisi; j++)
        {
            if (strcmp(ogrenciler[i].aldigiDersler[j].dersAdi, dersAdi) == 0 &&
                ogrenciler[i].aldigiDersler[j].puan > ortalamaDers)
            {
                printf("Ogrenci Adi: %s, Puani: %hu\n", ogrenciler[i].ogrAdi, ogrenciler[i].aldigiDersler[j].puan);
            }
        }
    }
}

// 9. Tüm öğrenci bilgilerini bir txt dosyasına yazan fonk.
void ogrenciBilgileriniDosyayaYaz(Ogrenci *ogrenciler, int ogrenciSayisi, const char *dosyaAdi)
{
    FILE *dosya = fopen(dosyaAdi, "w");

    if (dosya == NULL)
    {
        printf("Dosya acma hatasi! '%s' dosyasi acilamadi.\n", dosyaAdi);
        perror("Dosya acma hatasi");
        return;
    }

    for (int i = 0; i < ogrenciSayisi; i++)
    {
        fprintf(dosya, "Ogrenci Adi: %s\n", ogrenciler[i].ogrAdi);
        fprintf(dosya, "Ogrenci Soyadi: %s\n", ogrenciler[i].ogrSoyAdi);
        fprintf(dosya, "Bolumu: %s\n", ogrenciler[i].bolumu);
        fprintf(dosya, "Ortalama: %.2f\n", ogrenciler[i].ortalama);
        fprintf(dosya, "Aldigi Ders Sayisi: %d\n", ogrenciler[i].dersSayisi);
        fprintf(dosya, "Aldigi Dersler:\n");
        for (int j = 0; j < ogrenciler[i].dersSayisi; j++)
        {
            fprintf(dosya, "Ders %d: %s, Kredi: %hu, Puan: %hu\n", j + 1,
                    ogrenciler[i].aldigiDersler[j].dersAdi,
                    ogrenciler[i].aldigiDersler[j].kredi,
                    ogrenciler[i].aldigiDersler[j].puan);
        }
        fprintf(dosya, "\n");
    }

    printf("Ogrenci bilgileri '%s' dosyasina basariyla yazildi.\n", dosyaAdi);

    fclose(dosya);
}


Ogrenci dosyadanOgrenciOku(FILE *file) {
    char temp[256]; // Geçici bir dizi
    
    // Ogrenci bilgilerini okuma
    fgets(temp, sizeof(temp), file); // Öğrenci Adı
    char *ogrAdi = strdup(strchr(temp, ':') + 2);

    fgets(temp, sizeof(temp), file); // Öğrenci Soyadı
    char *ogrSoyAdi = strdup(strchr(temp, ':') + 2);

    fgets(temp, sizeof(temp), file); // Bölümü
    char *bolumu = strdup(strchr(temp, ':') + 2);

    fgets(temp, sizeof(temp), file); // Ortalama
    float ortalama = atof(strchr(temp, ':') + 2);

    fgets(temp, sizeof(temp), file); // Aldığı Ders Sayısı
    int dersSayisi = atoi(strchr(temp, ':') + 2);

    char *bolum = strdup(bolumu);
    // Aldığı dersleri okuma ve Ders struct'larını oluşturma
    Ders *aldigiDersler = (Ders *)malloc(sizeof(Ders) * 1);
    
    fgets(temp, sizeof(temp), file);

    for (int i = 0; i < dersSayisi; i++) {
        fgets(temp, sizeof(temp), file);

        int kursIndex;
        unsigned short int kredi,puan;
        char *dersAdi;  

        sscanf(temp, "Ders %d: %[^,], Kredi: %hu, Puan: %hu", &kursIndex, dersAdi, &kredi, &puan);
        Ders ders1 = createDers(dersAdi,kredi,puan);
        aldigiDersler[i] = ders1;      
    }
    
    fgets(temp, sizeof(temp), file);
    Ogrenci yeniOgrenci = createOgrenci(ogrAdi, ogrSoyAdi, bolum, aldigiDersler, dersSayisi, ortalama);
    return yeniOgrenci;
}
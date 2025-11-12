/*
 * @file main.c
 * @description Projede kullanılan fonksiyonların test edildiği dosya
 * @assignment Birinci proje ödevi
 * @date 29.11.2023
 * @author Osman Talha Üzmez  - osmantalha.uzmez@stu.fsm.edu.tr
 */

#include "Proje.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int main(int argc, char *argv[])
{
    FILE *dosya = fopen(argv[1], "r");
    Ogrenci okunanOgrenci = dosyadanOgrenciOku(dosya);
    // Dersleri oluşturma
    Ders dersler[] = {
        createDers("Matematik", 4, 0),
        createDers("Fizik", 3, 0),
        createDers("Kimya", 5, 0),
        createDers("Biyoloji", 4, 0),
        createDers("Tarih", 3, 0)};

    // Her öğrencinin aldığı ders notlarını farklı atama
    unsigned short int notlarOgrenci1[] = {80, 75, 90, 85, 70};
    unsigned short int notlarOgrenci2[] = {85, 72, 88, 90, 65};
    unsigned short int notlarOgrenci3[] = {75, 80, 92, 78, 85};

    
    // Genel ortalama değerlerini hesapla
   
    int ogrenciSayisi = 4;
    float ortalamaOgrenci1 = calculateGeneralAverage(notlarOgrenci1, 5);
    float ortalamaOgrenci2 = calculateGeneralAverage(notlarOgrenci2, 5);
    float ortalamaOgrenci3 = calculateGeneralAverage(notlarOgrenci3, 5);


    // dinamik öğrenci dizisi
    Ogrenci *ogrenciDizisi = malloc(ogrenciSayisi * sizeof(Ogrenci));

    ogrenciDizisi[0] = createOgrenci("Zeynep Nursena", "Kutuk", "Bilgisayar Muhendisligi", dersler, 5,ortalamaOgrenci1);
    for (int i = 0; i < 5; i++)
    {
        ogrenciDizisi[0].aldigiDersler[i].puan = notlarOgrenci1[i];
    }

    // Öğrenci 2
    ogrenciDizisi[1] = createOgrenci("Mahmud Bera", "Karagoz", "Eczacilik", dersler, 5,ortalamaOgrenci2);

    for (int i = 0; i < 5; i++)
    {
        ogrenciDizisi[1].aldigiDersler[i].puan = notlarOgrenci2[i];
    }

    // Öğrenci 3
    ogrenciDizisi[2] = createOgrenci("Osman Talha", "Uzmez", "Tip", dersler, 5,ortalamaOgrenci3);

    for (int i = 0; i < 5; i++)
    {
        ogrenciDizisi[2].aldigiDersler[i].puan = notlarOgrenci3[i];
    }

    // Ogrenci 4, dosyadan okunan ogrenci
    ogrenciDizisi[3] = okunanOgrenci;
    fclose(dosya);

    // Öğrenci dizisindeki tüm öğrencilerin bilgilerini yazdırma
    printOgrenciDizisi(ogrenciDizisi, ogrenciSayisi);

    printf("----------------------------------------------\n");
    // Özel olarak bir ögrencinin bilgilerini yazdirma
    printOgrenciInfo(&ogrenciDizisi[1]);

    printf("----------------------------------------------\n");

    // Her dersin ortalamasını hesaplayıp yazdırma
    printf("Butun derslerin genel ortalamalari : \n");

    for (int i = 0; i < 5; i++)
    {
        float dersOrtalamasi = dersOrtalamaHesapla(ogrenciDizisi, ogrenciSayisi, dersler[i].dersAdi);
        printf("%s Dersi Ortalamasi: %.2f\n", dersler[i].dersAdi, dersOrtalamasi);
    }

    printf("----------------------------------------------\n");

    char *dersAdi = "Fizik"; // Hesaplanacak dersin adı
    float standartSapma = dersStandartSapmaHesapla(ogrenciDizisi, ogrenciSayisi, dersAdi);

    if (standartSapma >= 0)
    {
        printf("'%s' dersinin standart sapmasi: %.2f\n", dersAdi, standartSapma);
    }
    else
    {
        printf("Belirtilen ders adiyla eslesen bir ders bulunamadi.\n");
    }

    printf("----------------------------------------------\n");

    Ders *ders1 = &dersler[1]; // İlk ders
    Ders *ders2 = &dersler[1]; // İkinci ders

    float kovaryans = dersKovaryansHesapla(ogrenciDizisi, ogrenciSayisi, ders1, ders2);
    printf("Kovaryans: %.2f\n", kovaryans);

    printf("----------------------------------------------\n");

    yuksekNotAlanlariListele(ogrenciDizisi, ogrenciSayisi, "Fizik"); // Fizik dersinin ortalama puanından yüksek not alan öğrencileri listeleyecek
    printf("----------------------------------------------\n");

    yuksekNotAlanlariListele(ogrenciDizisi, ogrenciSayisi, "Matematik"); // Fizik dersinin ortalama puanından yüksek not alan öğrencileri listeleyecek
    printf("----------------------------------------------\n");

    ogrenciBilgileriniDosyayaYaz(ogrenciDizisi, ogrenciSayisi, "ogrenci.txt");
    printf("----------------------------------------------\n");

    free(ogrenciDizisi);

    return 0;
}

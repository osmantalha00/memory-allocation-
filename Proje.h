/*
 * @file Proje.h
 * @description Projede kullanılacak fonksiyonların prototiplerinin bulunduğu dosya
 * @assignment Birinci proje ödevi
 * @date 29.11.2023
 * @author Osman Talha Uzmez - osmantalha.uzmez@stu.fsm.edu.tr
 */

#include <stdio.h>
typedef struct
{
    char *dersAdi;
    unsigned short int kredi;
    unsigned short int puan;
} Ders;

typedef struct
{
    char *ogrAdi;
    char *ogrSoyAdi;
    char *bolumu;
    float ortalama;
    Ders *aldigiDersler;
    int dersSayisi;
} Ogrenci;


Ders createDers(char *dersAdi, unsigned short int kredi, unsigned short int puan);
float calculateGeneralAverage(unsigned short int *notlar, int notSayisi);
Ogrenci createOgrenci(char *ogrAdi, char *ogrSoyAdi, char *bolumu, Ders *aldigiDersler, int dersSayisi, float ortalama);
void printOgrenciInfo(Ogrenci *ogrenci);
void printOgrenciDizisi(Ogrenci *ogrenciler, int ogrenciSayisi);
float dersOrtalamaHesapla(Ogrenci *ogrenciler, int ogrenciSayisi, char *dersAdi);
float dersStandartSapmaHesapla(Ogrenci *ogrenciler, int ogrenciSayisi, char *dersAdi);
float dersKovaryansHesapla(Ogrenci *ogrenciler, int ogrenciSayisi, Ders *ders1, Ders *ders2);
void yuksekNotAlanlariListele(Ogrenci *ogrenciler, int ogrenciSayisi, char *dersAdi);
void ogrenciBilgileriniDosyayaYaz(Ogrenci *ogrenciler, int ogrenciSayisi, const char *dosyaAdi);
Ogrenci dosyadanOgrenciOku(FILE *file);






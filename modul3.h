#ifndef MODUL3_H
#define MODUL3_H

#include "veri_yapilari.h"
#include <string>

// Siralama algoritmalari performans metrikleri
struct SiralamaSonuc {
    long long karsilastirma;
    long long islemSayisi; // Bubble ve Quick icin takas, Insertion icin kaydirma
};

// Siralama algoritmalari
SiralamaSonuc bubbleSortSayfa(Kitap dizi[], int n);
SiralamaSonuc insertionSortSayfa(Kitap dizi[], int n);
void quickSortId(Kitap dizi[], int low, int high, SiralamaSonuc& sonuc);

// Ikili arama (ID'ye gore sirali dizi uzerinde)
int binarySearchId(const Kitap dizi[], int n, int arananId, int& adimSayisi);

// Dizi yazdirma yardimcisi
void kitapDizisiYazdir(const Kitap dizi[], int n, const std::string& baslik);

#endif

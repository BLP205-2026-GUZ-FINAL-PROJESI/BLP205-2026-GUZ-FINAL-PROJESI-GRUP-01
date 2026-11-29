#include "modul3.h"
#include <iomanip>
#include <iostream>

static void kitapTakas(Kitap& a, Kitap& b) {
    Kitap gecici = a;
    a = b;
    b = gecici;
}

SiralamaSonuc bubbleSortSayfa(Kitap dizi[], int n) {
    SiralamaSonuc sonuc{0, 0};
    for (int i = 0; i < n - 1; ++i) {
        bool takasOldu = false;
        for (int j = 0; j < n - i - 1; ++j) {
            sonuc.karsilastirma++;
            if (dizi[j].sayfaSayisi > dizi[j + 1].sayfaSayisi) {
                kitapTakas(dizi[j], dizi[j + 1]);
                sonuc.islemSayisi++;
                takasOldu = true;
            }
        }
        if (!takasOldu) {
            break;
        }
    }
    return sonuc;
}

SiralamaSonuc insertionSortSayfa(Kitap dizi[], int n) {
    SiralamaSonuc sonuc{0, 0};
    for (int i = 1; i < n; ++i) {
        Kitap anahtar = dizi[i];
        int j = i - 1;
        while (j >= 0) {
            sonuc.karsilastirma++;
            if (dizi[j].sayfaSayisi > anahtar.sayfaSayisi) {
                dizi[j + 1] = dizi[j];
                sonuc.islemSayisi++;
                j--;
            } else {
                break;
            }
        }
        dizi[j + 1] = anahtar;
    }
    return sonuc;
}

static int partitionId(Kitap dizi[], int low, int high, SiralamaSonuc& sonuc) {
    int pivot = dizi[high].id;
    int i = low - 1;

    for (int j = low; j < high; ++j) {
        sonuc.karsilastirma++;
        if (dizi[j].id <= pivot) {
            i++;
            if (i != j) {
                kitapTakas(dizi[i], dizi[j]);
                sonuc.islemSayisi++;
            }
        }
    }
    if (i + 1 != high) {
        kitapTakas(dizi[i + 1], dizi[high]);
        sonuc.islemSayisi++;
    }
    return i + 1;
}

void quickSortId(Kitap dizi[], int low, int high, SiralamaSonuc& sonuc) {
    if (low < high) {
        int pi = partitionId(dizi, low, high, sonuc);
        quickSortId(dizi, low, pi - 1, sonuc);
        quickSortId(dizi, pi + 1, high, sonuc);
    }
}

int binarySearchId(const Kitap dizi[], int n, int arananId, int& adimSayisi) {
    adimSayisi = 0;
    int sol = 0;
    int sag = n - 1;

    while (sol <= sag) {
        adimSayisi++;
        int orta = sol + (sag - sol) / 2;
        if (dizi[orta].id == arananId) {
            return orta;
        }
        if (dizi[orta].id < arananId) {
            sol = orta + 1;
        } else {
            sag = orta - 1;
        }
    }
    return -1;
}

void kitapDizisiYazdir(const Kitap dizi[], int n, const std::string& baslik) {
    std::cout << "\n--- " << baslik << " ---\n";
    for (int i = 0; i < n; ++i) {
        std::cout << "  [" << i << "] ID: " << std::setw(4) << dizi[i].id
                  << " | Ad: " << std::setw(28) << std::left << dizi[i].ad
                  << " | Yazar: " << std::setw(20) << std::left << dizi[i].yazar
                  << std::right << " | Sayfa: " << dizi[i].sayfaSayisi << "\n";
    }
}

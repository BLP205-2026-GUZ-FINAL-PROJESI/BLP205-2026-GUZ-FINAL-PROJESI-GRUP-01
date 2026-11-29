#include "modul1.h"
#include "modul2.h"
#include "modul3.h"
#include "modul4.h"
#include "veri_yapilari.h"
#include <iostream>
#include <string>

static const std::string KATALOG_DOSYASI = "katalog_kayitlari.txt";

static Kitap kullanicidanKitapAl() {
    Kitap k;
    k.id = tamSayiOku("Kitap ID giriniz: ");
    k.ad = metinOku("Kitap adi giriniz: ");
    k.yazar = metinOku("Yazar adi giriniz: ");
    k.sayfaSayisi = tamSayiOku("Sayfa sayisi giriniz: ");
    return k;
}

static void ornekVerileriYukle(KitapKatalog& katalog, DuyuruDugum*& duyuruHead,
                               YiginDugum*& islemYigini, Kuyruk& beklemeKuyrugu,
                               KampusGraf& kampus) {
    kitapSonaEkle(katalog, {105, "Veri Yapilari ve Alg.", "Ali Veli", 380});
    kitapSonaEkle(katalog, {101, "C++ Programlama", "Mehmet Kaya", 520});
    kitapSonaEkle(katalog, {108, "Isletim Sistemleri", "Ayse Demir", 450});
    kitapSonaEkle(katalog, {103, "Veritabani Yonetimi", "Fatma Yilmaz", 290});
    kitapSonaEkle(katalog, {102, "Bilgisayar Aglari", "Can Ozkan", 610});

    duyuruEkle(duyuruHead, "Final proje teslim tarihi 6 Aralik 2026'dir.");
    duyuruEkle(duyuruHead, "Kutuphane hafta ici 08:30 - 22:00 arasi aciktir.");
    duyuruEkle(duyuruHead, "Odunc kitap suresi 15 gundur.");

    yiginPush(islemYigini, "Baslangic: Ornek kitap katalogu yuklendi.");
    yiginPush(islemYigini, "Baslangic: Duyuru panosu olusturuldu.");

    kuyrukEnqueue(beklemeKuyrugu, "202407012152", "Bahadir Karasu", "C++ Programlama");
    kuyrukEnqueue(beklemeKuyrugu, "202407012110", "Adnan Alperen Ustun", "Veri Yapilari ve Alg.");
    kuyrukEnqueue(beklemeKuyrugu, "202407012153", "Doruk Ulas Yildiz", "Bilgisayar Aglari");

    kampusGrafOlustur(kampus);
    std::cout << "[OK] Tum moduller icin ornek veriler basariyla bellege yuklendi!\n";
}

static void modul1Menusu(KitapKatalog& katalog, DuyuruDugum*& duyuruHead, YiginDugum*& islemYigini) {
    while (true) {
        std::cout << "\n--- [MODUL 1: BAGLI LISTELER & DOSYA ISLEMLERI] ---\n"
                  << "1. Kitap Basa Ekle (Cift Yonlu Bagli Liste)\n"
                  << "2. Kitap Sona Ekle (Cift Yonlu Bagli Liste)\n"
                  << "3. Kitap Araya Ekle (Hedef ID Oncesine)\n"
                  << "4. Kitap Sil (ID ile)\n"
                  << "5. Kitaplari Bastan Sona Listele (next ile Ileri)\n"
                  << "6. Kitaplari Sondan Basa Listele (prev ile Ters)\n"
                  << "7. Katalog Istatistik Analizi (Toplam, Ortalama, Min, Max, Filtre)\n"
                  << "8. Dairesel Bagli Liste Duyuru Panosunu Goruntule / Ekle\n"
                  << "9. Katalogu Dosyaya Yaz (ofstream) ve Dosyadan Oku (ifstream)\n"
                  << "0. Ana Menuye Don\n";

        int secim = tamSayiOku("Alt Seciminiz: ");
        if (secim == 0) {
            return;
        }

        switch (secim) {
            case 1: {
                Kitap k = kullanicidanKitapAl();
                if (kitapBasaEkle(katalog, k)) {
                    std::cout << "[+] Kitap basariyla basa eklendi.\n";
                    yiginPush(islemYigini, "Modul 1: Kitap basa eklendi (ID " + std::to_string(k.id) + ")");
                }
                break;
            }
            case 2: {
                Kitap k = kullanicidanKitapAl();
                if (kitapSonaEkle(katalog, k)) {
                    std::cout << "[+] Kitap basariyla sona eklendi.\n";
                    yiginPush(islemYigini, "Modul 1: Kitap sona eklendi (ID " + std::to_string(k.id) + ")");
                }
                break;
            }
            case 3: {
                int hedefId = tamSayiOku("Hangi ID'nin oncesine eklensin? ");
                Kitap k = kullanicidanKitapAl();
                if (kitapArayaEkle(katalog, hedefId, k)) {
                    std::cout << "[+] Kitap basariyla ID " << hedefId << " oncesine eklendi.\n";
                    yiginPush(islemYigini, "Modul 1: Kitap araya eklendi (ID " + std::to_string(k.id) + ")");
                }
                break;
            }
            case 4: {
                int id = tamSayiOku("Silinecek kitap ID giriniz: ");
                if (kitapSil(katalog, id)) {
                    std::cout << "[-] Kitap (ID " << id << ") basariyla silindi.\n";
                    yiginPush(islemYigini, "Modul 1: Kitap silindi (ID " + std::to_string(id) + ")");
                }
                break;
            }
            case 5:
                ileriListele(katalog);
                break;
            case 6:
                geriListele(katalog);
                break;
            case 7: {
                int esik = tamSayiOku("Sayfa sayisi filtre esigi giriniz (orn: 400): ");
                katalogAnaliz(katalog, esik);
                break;
            }
            case 8: {
                duyuruListele(duyuruHead);
                int ekle = tamSayiOku("Yeni duyuru eklemek ister misiniz? (1: Evet, 0: Hayir): ");
                if (ekle == 1) {
                    std::string mesaj = metinOku("Duyuru metni giriniz: ");
                    duyuruEkle(duyuruHead, mesaj);
                    std::cout << "[+] Duyuru dairesel listeye eklendi.\n";
                    yiginPush(islemYigini, "Modul 1: Yeni duyuru eklendi.");
                    duyuruListele(duyuruHead);
                }
                break;
            }
            case 9:
                if (katalogDosyayaYaz(katalog, KATALOG_DOSYASI)) {
                    katalogDosyadanOkuVeGoster(KATALOG_DOSYASI);
                    yiginPush(islemYigini, "Modul 1: Katalog dosyaya yazildi ve okundu.");
                }
                break;
            default:
                std::cout << "[HATA] Gecersiz alt menu secimi!\n";
        }
    }
}

static void modul2Menusu(YiginDugum*& islemYigini, Kuyruk& beklemeKuyrugu) {
    while (true) {
        std::cout << "\n--- [MODUL 2: YIGIN (STACK) & KUYRUK (QUEUE)] ---\n"
                  << "1. Odunc Sirasina Ogrenci Ekle (Queue - Enqueue)\n"
                  << "2. Siradaki Ogrenciye Kitap Ver ve Cikar (Queue - Dequeue)\n"
                  << "3. Bekleyen Ogrenci Kuyrugunu Listele (FIFO)\n"
                  << "4. Islem Gecmisi Yiginini Goruntule (Stack - LIFO)\n"
                  << "5. En Son Yapilan Islemi Gor (Stack - Peek/Top)\n"
                  << "6. Son Islemi Geri Al / Yigindan Cikar (Stack - Pop/Undo)\n"
                  << "7. Islem Gecmisini Yigina Manuel Ekle (Stack - Push)\n"
                  << "0. Ana Menuye Don\n";

        int secim = tamSayiOku("Alt Seciminiz: ");
        if (secim == 0) {
            return;
        }

        switch (secim) {
            case 1: {
                std::string no = metinOku("Ogrenci numarasi: ");
                std::string ad = metinOku("Ogrenci ad-soyad: ");
                std::string kitap = metinOku("Talep edilen kitap: ");
                kuyrukEnqueue(beklemeKuyrugu, no, ad, kitap);
                std::cout << "[+] Ogrenci kuyruga eklendi.\n";
                yiginPush(islemYigini, "Modul 2: Kuyruga eklendi (" + ad + ")");
                break;
            }
            case 2: {
                std::string bilgi;
                if (kuyrukDequeue(beklemeKuyrugu, bilgi)) {
                    std::cout << "[OK] Hizmet verildi ve kuyruktan cikarildi: " << bilgi << "\n";
                    yiginPush(islemYigini, "Modul 2: Kuyruktan cikarildi (" + bilgi + ")");
                }
                break;
            }
            case 3:
                kuyrukListele(beklemeKuyrugu);
                break;
            case 4:
                yiginListele(islemYigini);
                break;
            case 5:
                yiginPeek(islemYigini);
                break;
            case 6: {
                std::string cikarilan;
                if (yiginPop(islemYigini, cikarilan)) {
                    std::cout << "[POP / UNDO] Yigindan cikarilan islem: " << cikarilan << "\n";
                }
                break;
            }
            case 7: {
                std::string aciklama = metinOku("Yigina eklenecek islem aciklamasi: ");
                yiginPush(islemYigini, aciklama);
                std::cout << "[+] Islem yigina eklendi.\n";
                break;
            }
            default:
                std::cout << "[HATA] Gecersiz alt menu secimi!\n";
        }
    }
}

static void modul3Menusu(const KitapKatalog& katalog, YiginDugum*& islemYigini) {
    while (true) {
        std::cout << "\n--- [MODUL 3: SIRALAMA VE ARAMA ALGORITMALARI] ---\n"
                  << "1. Bubble Sort vs Insertion Sort (Sayfa Sayisina Gore Karsilastirma)\n"
                  << "2. Quick Sort (ID'ye Gore) ve Binary Search (Ikili Arama)\n"
                  << "0. Ana Menuye Don\n";

        int secim = tamSayiOku("Alt Seciminiz: ");
        if (secim == 0) {
            return;
        }

        int n = 0;
        Kitap* orijinal = katalogDiziyeAktar(katalog, n);
        if (orijinal == nullptr || n == 0) {
            std::cout << "[UYARI] Katalog bos oldugu icin siralama/arama yapilamiyor.\n";
            continue;
        }

        if (secim == 1) {
            Kitap* diziBubble = new Kitap[n];
            Kitap* diziInsertion = new Kitap[n];
            for (int i = 0; i < n; ++i) {
                diziBubble[i] = orijinal[i];
                diziInsertion[i] = orijinal[i];
            }

            SiralamaSonuc bSonuc = bubbleSortSayfa(diziBubble, n);
            SiralamaSonuc iSonuc = insertionSortSayfa(diziInsertion, n);

            kitapDizisiYazdir(diziBubble, n, "BUBBLE SORT SONUCU (SAYFA SAYISINA GORE)");
            std::cout << "Bubble Sort    -> Karsilastirma: " << bSonuc.karsilastirma
                      << " | Takas: " << bSonuc.islemSayisi << "\n";

            kitapDizisiYazdir(diziInsertion, n, "INSERTION SORT SONUCU (SAYFA SAYISINA GORE)");
            std::cout << "Insertion Sort -> Karsilastirma: " << iSonuc.karsilastirma
                      << " | Kaydirma: " << iSonuc.islemSayisi << "\n";

            yiginPush(islemYigini, "Modul 3: Bubble vs Insertion Sort karsilastirildi.");
            delete[] diziBubble;
            delete[] diziInsertion;
        } else if (secim == 2) {
            SiralamaSonuc qSonuc{0, 0};
            quickSortId(orijinal, 0, n - 1, qSonuc);
            kitapDizisiYazdir(orijinal, n, "QUICK SORT SONUCU (ID'YE GORE)");
            std::cout << "Quick Sort -> Karsilastirma: " << qSonuc.karsilastirma
                      << " | Takas: " << qSonuc.islemSayisi << "\n";

            int arananId = tamSayiOku("\nBinary Search ile aranacak kitap ID giriniz: ");
            int adim = 0;
            int indeks = binarySearchId(orijinal, n, arananId, adim);
            if (indeks != -1) {
                std::cout << "[BULUNDU] Indeks: " << indeks
                          << " | Adim Sayisi: " << adim
                          << " | Kitap: " << orijinal[indeks].ad
                          << " (" << orijinal[indeks].yazar << ", "
                          << orijinal[indeks].sayfaSayisi << " sayfa)\n";
            } else {
                std::cout << "[BULUNAMADI] ID " << arananId
                          << " kayitlarda yok. Arama Adim Sayisi: " << adim << "\n";
            }
            yiginPush(islemYigini, "Modul 3: Quick Sort + Binary Search (ID " + std::to_string(arananId) + ")");
        } else {
            std::cout << "[HATA] Gecersiz alt menu secimi!\n";
        }

        delete[] orijinal;
    }
}

static void modul4Menusu(const KampusGraf& kampus, YiginDugum*& islemYigini) {
    while (true) {
        std::cout << "\n--- [MODUL 4: GRAF (GRAPH) VERI YAPISI & KAMPUS ROTA ANALIZI] ---\n"
                  << "1. Kampus Binalari Komsuluk Matrisini Goruntule (2B Dizi)\n"
                  << "2. Graf BFS (Genislik Oncelikli Arama) Gezinmesi\n"
                  << "3. Graf DFS (Derinlik Oncelikli Arama) Gezinmesi\n"
                  << "4. Iki Kampus Binasi Arasi En Kisa Rota (Dijkstra Algoritmasi)\n"
                  << "0. Ana Menuye Don\n";

        int secim = tamSayiOku("Alt Seciminiz: ");
        if (secim == 0) {
            return;
        }

        switch (secim) {
            case 1:
                matrisYazdir(kampus);
                break;
            case 2: {
                binalariListele(kampus);
                int bas = tamSayiOku("BFS baslangic bina numarasi (0-5): ");
                bfsGezinme(kampus, bas);
                yiginPush(islemYigini, "Modul 4: BFS gezinmesi (Baslangic " + std::to_string(bas) + ")");
                break;
            }
            case 3: {
                binalariListele(kampus);
                int bas = tamSayiOku("DFS baslangic bina numarasi (0-5): ");
                dfsGezinme(kampus, bas);
                yiginPush(islemYigini, "Modul 4: DFS gezinmesi (Baslangic " + std::to_string(bas) + ")");
                break;
            }
            case 4: {
                binalariListele(kampus);
                int bas = tamSayiOku("Baslangic bina numarasi (0-5): ");
                int hedef = tamSayiOku("Hedef bina numarasi (0-5): ");
                dijkstraEnKisaRota(kampus, bas, hedef);
                yiginPush(islemYigini, "Modul 4: Dijkstra rota (" + std::to_string(bas) + " -> " + std::to_string(hedef) + ")");
                break;
            }
            default:
                std::cout << "[HATA] Gecersiz alt menu secimi!\n";
        }
    }
}

static void hizliTamDemo(KitapKatalog& katalog, DuyuruDugum* duyuruHead,
                         YiginDugum* islemYigini, const Kuyruk& beklemeKuyrugu,
                         const KampusGraf& kampus) {
    std::cout << "\n====================================================\n"
              << " HIZLI TAM DEMO: 4 MODULUN TUM ISLEVLERI CALISTIRILIYOR\n"
              << "====================================================\n";

    // Modul 1 Demo
    ileriListele(katalog);
    geriListele(katalog);
    katalogAnaliz(katalog, 400);
    duyuruListele(duyuruHead);
    if (katalogDosyayaYaz(katalog, KATALOG_DOSYASI)) {
        katalogDosyadanOkuVeGoster(KATALOG_DOSYASI);
    }

    // Modul 2 Demo
    kuyrukListele(beklemeKuyrugu);
    yiginListele(islemYigini);
    yiginPeek(islemYigini);

    // Modul 3 Demo
    int n = 0;
    Kitap* dizi = katalogDiziyeAktar(katalog, n);
    if (dizi != nullptr && n > 0) {
        Kitap* kopya = new Kitap[n];
        for (int i = 0; i < n; ++i) {
            kopya[i] = dizi[i];
        }
        SiralamaSonuc bSonuc = bubbleSortSayfa(kopya, n);
        std::cout << "\n[DEMO] Bubble Sort -> Karsilastirma: " << bSonuc.karsilastirma
                  << ", Takas: " << bSonuc.islemSayisi << "\n";

        SiralamaSonuc qSonuc{0, 0};
        quickSortId(dizi, 0, n - 1, qSonuc);
        kitapDizisiYazdir(dizi, n, "DEMO: QUICK SORT (ID'YE GORE)");

        int adim = 0;
        int idx = binarySearchId(dizi, n, 105, adim);
        std::cout << "[DEMO] Binary Search (ID 105) -> Indeks: " << idx << ", Adim: " << adim << "\n";
        int idxYok = binarySearchId(dizi, n, 999, adim);
        std::cout << "[DEMO] Binary Search (ID 999) -> Indeks: " << idxYok << ", Adim: " << adim << "\n";

        delete[] kopya;
        delete[] dizi;
    }

    // Modul 4 Demo
    matrisYazdir(kampus);
    bfsGezinme(kampus, 0);
    dfsGezinme(kampus, 0);
    dijkstraEnKisaRota(kampus, 0, 5);
}

int main() {
    KitapKatalog katalog;
    DuyuruDugum* duyuruHead = nullptr;
    YiginDugum* islemYigini = nullptr;
    Kuyruk beklemeKuyrugu;
    KampusGraf kampus;

    katalogBaslat(katalog);
    yiginBaslat(islemYigini);
    kuyrukBaslat(beklemeKuyrugu);

    ornekVerileriYukle(katalog, duyuruHead, islemYigini, beklemeKuyrugu, kampus);

    while (true) {
        std::cout << "\n=============================================================\n"
                  << " DOGUS UNIVERSITESI MYO - BLP 205 VERI YAPILARI FINAL PROJESI\n"
                  << " KAMPUS KUTUPHANE VE OGRENCI HIZMETLERI OTOMASYONU (C++)\n"
                  << "=============================================================\n"
                  << "[1] MODUL 1 (1. Ogrenci): Bagli Listeler (Cift Yonlu & Dairesel) ve Dosya\n"
                  << "[2] MODUL 2 (2. Ogrenci): Yigin (Stack - Undo) ve Kuyruk (Queue - Sira)\n"
                  << "[3] MODUL 3 (3. Ogrenci): Siralama ve Arama Algoritmalari\n"
                  << "[4] MODUL 4 (4. Ogrenci): Graf (Graph - Matris, BFS, DFS, En Kisa Yol)\n"
                  << "[5] HIZLI TAM DEMO: 4 Modulun Tum Fonksiyonlarini Sirayla Calistir\n"
                  << "[0] Bellegi Temizle (delete) ve Cikis\n";

        int secim = tamSayiOku("Seciminiz: ");
        switch (secim) {
            case 1:
                modul1Menusu(katalog, duyuruHead, islemYigini);
                break;
            case 2:
                modul2Menusu(islemYigini, beklemeKuyrugu);
                break;
            case 3:
                modul3Menusu(katalog, islemYigini);
                break;
            case 4:
                modul4Menusu(kampus, islemYigini);
                break;
            case 5:
                hizliTamDemo(katalog, duyuruHead, islemYigini, beklemeKuyrugu, kampus);
                break;
            case 0:
                kitapListesiTemizle(katalog);
                duyuruListesiTemizle(duyuruHead);
                yiginTemizle(islemYigini);
                kuyrukTemizle(beklemeKuyrugu);
                std::cout << "[OK] Tum dinamik bellek temizlendi (delete). Programdan cikiliyor...\n";
                return 0;
            default:
                std::cout << "[HATA] Gecersiz secim! Lutfen 0-5 arasi bir deger giriniz.\n";
        }
    }
}

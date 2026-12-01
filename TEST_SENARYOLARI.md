# Test Senaryolari Tablosu

**Proje:** Kampus Kutuphanesi ve Ogrenci Hizmetleri Otomasyonu (BLP 205 - Veri Yapilari)

| No | Test Kategorisi | Denenen Girdi / Islem | Beklenen Sonuc | Durum |
| :--- | :--- | :--- | :--- | :--- |
| 1 | **Bos Kitap Listesi** | Tum kitaplar silindikten sonra `ileriListele`, `geriListele`, `katalogAnaliz` ve Modul 3 siralama seceneklerini calistirma | Program cokmeden `[BILGI] Kitap katalogu su anda bos.` uyarisi verir. | Hazir |
| 2 | **Kitap Ekleme ve Silme** | Basa ekleme, sona ekleme, hedef ID oncesine ekleme; ilk, orta ve son dugumu ID ile silme; olmayan ID silme denemesi | Tum `prev`/`next` baglantilari dogru guncellenir; olmayan ID icin `[HATA]` mesaji gosterilir. | Hazir |
| 3 | **Liste Yonleri** | `next` ile bastan sona ve `prev` ile sondan basa listeleme | Ayni kayitlar birbirinin tam tersi sirada listelenir. | Hazir |
| 4 | **Dairesel Duyuru Listesi** | Duyuru ekleme ve `duyuruListele` calistirma | Baslangic dugumune donene kadar 1 tam tur yazdirilir; sonsuz dongu olusmaz. | Hazir |
| 5 | **Dosya Islemleri** | Modul 1 secenek `9` ile `katalog_kayitlari.txt` dosyasina yazma ve dosyadan okuyup ekrana basma | Kayitlar `|` ayiraciyla yazilir, yeniden acilip satir satir okunarak gosterilir. | Hazir |
| 6 | **Stack ve Queue** | Bos yiginda `Pop`/`Peek`, bos kuyrukta `Dequeue`; yeni ogrenciler ekleyip FIFO sirasiyla cikarma | Bos durumlarda uyari verilir; Queue FIFO, Stack LIFO mantigini korur. | Hazir |
| 7 | **Siralama ve Arama** | Bubble Sort vs Insertion Sort (sayfa sayisi), Quick Sort (ID) + Binary Search (bulunan ID `105` ve bulunamayan ID `999`) | Siralama dogru calisir, karsilastirma/takas/kaydirma sayilari ve Binary Search adim sayisi raporlanir. | Hazir |
| 8 | **Graf ve Dijkstra** | 6x6 komsuluk matrisi yazdirma, `0` baslangicli BFS ve DFS, `0 -> 5` Dijkstra sorgusu, gecersiz bina no (`9`) | Matris, BFS, DFS ve Dijkstra mesafe/rota dogru basilir; gecersiz bina no icin hata mesaji verilir. | Hazir |

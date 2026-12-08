#include <stdio.h>
#include <stdbool.h>

#define DERS_SAYISI 6
#define OGRENCI_SAYISI 4
const char* dersIsimleri[DERS_SAYISI] = {"d0", "d1", "d2", "d3", "d4", "d5"};

// 1. Görev: Öğrenci-Ders kayıt matrisinden Çakışma Grafı (Komşuluk Matrisi) oluşturma
void grafOlustur(int kayitlar[OGRENCI_SAYISI][DERS_SAYISI], int komsuluk[DERS_SAYISI][DERS_SAYISI]) {
    // Matrisi sıfırla
    for (int i = 0; i < DERS_SAYISI; i++) {
        for (int j = 0; j < DERS_SAYISI; j++) {
            komsuluk[i][j] = 0;
        }
    }

    // Aynı öğrenci tarafından alınan ders çiftleri arasına kenar (1) ekle
    for (int o = 0; o < OGRENCI_SAYISI; o++) {
        for (int i = 0; i < DERS_SAYISI; i++) {
            if (kayitlar[o][i] == 1) {
                for (int j = i + 1; j < DERS_SAYISI; j++) {
                    if (kayitlar[o][j] == 1) {
                        komsuluk[i][j] = 1;
                        komsuluk[j][i] = 1; // Yönsüz graf
                    }
                }
            }
        }
    }
}

// Komşuluk matrisini yazdırma
void matrisYazdir(int komsuluk[DERS_SAYISI][DERS_SAYISI]) {
    printf("--- Cakisma Grafi (Komsuluk Matrisi) ---\n    ");
    for (int i = 0; i < DERS_SAYISI; i++) printf("%s ", dersIsimleri[i]);
    printf("\n");

    for (int i = 0; i < DERS_SAYISI; i++) {
        printf("%s: ", dersIsimleri[i]);
        for (int j = 0; j < DERS_SAYISI; j++) {
            printf(" %d ", komsuluk[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// 2. ve 3. Görev: Welch-Powell Renklendirme Algoritması ve Raporlama
void welchPowellUygula(int komsuluk[DERS_SAYISI][DERS_SAYISI]) {
    int dereceler[DERS_SAYISI] = {0};
    int siraliDugumler[DERS_SAYISI];
    int renkler[DERS_SAYISI];

    // Her düğümün (dersin) derecesini hesapla ve başlangıç dizilerini doldur
    for (int i = 0; i < DERS_SAYISI; i++) {
        siraliDugumler[i] = i;
        renkler[i] = 0; // 0: Henüz boyanmamış
        for (int j = 0; j < DERS_SAYISI; j++) {
            if (komsuluk[i][j] == 1) {
                dereceler[i]++;
            }
        }
    }

    // Düğümleri derecelerine göre büyükten küçüğe sırala (Bubble Sort)
    for (int i = 0; i < DERS_SAYISI - 1; i++) {
        for (int j = 0; j < DERS_SAYISI - i - 1; j++) {
            if (dereceler[siraliDugumler[j]] < dereceler[siraliDugumler[j + 1]]) {
                int temp = siraliDugumler[j];
                siraliDugumler[j] = siraliDugumler[j + 1];
                siraliDugumler[j + 1] = temp;
            }
        }
    }

    int mevcutRenk = 0; // Oturum numarası
    int boyananSayisi = 0;

    // Boyanmamış düğüm kalmayana kadar devam et
    while (boyananSayisi < DERS_SAYISI) {
        mevcutRenk++;

        for (int i = 0; i < DERS_SAYISI; i++) {
            int adayDugum = siraliDugumler[i];

            // Düğüm henüz boyanmadıysa kontrol et
            if (renkler[adayDugum] == 0) {
                bool komsuVarMi = false;

                // Mevcut renge (oturuma) atanmış diğer düğümlerle komşu mu?
                for (int j = 0; j < DERS_SAYISI; j++) {
                    if (renkler[j] == mevcutRenk && komsuluk[adayDugum][j] == 1) {
                        komsuVarMi = true;
                        break;
                    }
                }

                // Komşusu yoksa bu oturuma (renge) ata
                if (!komsuVarMi) {
                    renkler[adayDugum] = mevcutRenk;
                    boyananSayisi++;
                }
            }
        }
    }

    // 3. Görev: Raporlama
    printf("Gerekli Minimum Sinav Oturumu Sayisi (Kromatik Sayi): %d\n", mevcutRenk);
    for (int r = 1; r <= mevcutRenk; r++) {
        printf("Oturum %d: ", r);
        for (int i = 0; i < DERS_SAYISI; i++) {
            if (renkler[i] == r) {
                printf("%s ", dersIsimleri[i]);
            }
        }
        printf("\n");
    }
    printf("--------------------------------------------------\n\n");
}

int main() {
    // Girdi Tablosu: Öğrenci - Ders Kayıt Listesi (1: Dersi alıyor, 0: Almıyor)
    // Sütunlar sırasıyla: d0, d1, d2, d3, d4, d5
    int ogrenciKayitlari[OGRENCI_SAYISI][DERS_SAYISI] = {
        {1, 1, 0, 0, 1, 0}, // Öğrenci-1: d0, d1, d4
        {1, 0, 1, 0, 1, 0}, // Öğrenci-2: d0, d2, d4
        {0, 0, 1, 1, 0, 1}, // Öğrenci-3: d2, d3, d5
        {0, 0, 0, 1, 1, 1}  // Öğrenci-4: d3, d4, d5
    };

    int komsulukMatrisi[DERS_SAYISI][DERS_SAYISI];

    printf("=== SENARYO 1: MEVCUT KAYIT DURUMU ===\n\n");
    grafOlustur(ogrenciKayitlari, komsulukMatrisi);
    matrisYazdir(komsulukMatrisi);
    welchPowellUygula(komsulukMatrisi);

    // 4. Görev: Dinamik Güncelleme Testi
    // Öğrenci-4 (indeks 3), d4 dersini (indeks 4) bırakıyor.
    printf("=== SENARYO 2: OGRENCI-4 'd4' DERSINI BIRAKTIKTAN SONRA ===\n\n");
    ogrenciKayitlari[3][4] = 0;

    grafOlustur(ogrenciKayitlari, komsulukMatrisi);
    matrisYazdir(komsulukMatrisi);
    welchPowellUygula(komsulukMatrisi);

    return 0;
}
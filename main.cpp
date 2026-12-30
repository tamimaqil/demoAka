#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include "demoAka.h"

void tampilkanCuplikanTrack(const std::vector<Track>& data, int limit = 5) {
    int n = (int)data.size();
    int show = std::min(limit, n);
    std::cout << "  [5 Track Danceability Terendah]\n";
    for (int i = 0; i < show; ++i) {
        std::cout << "    " << (i + 1) << ". " << std::fixed << std::setprecision(3)
                  << data[i].danceability << " | " << data[i].judul << " - " << data[i].artis << "\n";
    }
    if (n > show) {
        std::cout << "  [5 Track Danceability Tertinggi]\n";
        int start = std::max(show, n - limit);
        for (int i = start; i < n; ++i) {
            std::cout << "    " << (i + 1) << ". " << std::fixed << std::setprecision(3)
                      << data[i].danceability << " | " << data[i].judul << " - " << data[i].artis << "\n";
        }
    }
}

PivotStrategy inputPivot() {
    int p;
    std::cout << "  Pilih Pivot (1=Terakhir, 2=Acak, 3=Median tiga): ";
    std::cin >> p;
    if (p == 1) return PivotStrategy::AKHIR;
    if (p == 2) return PivotStrategy::ACAK;
    return PivotStrategy::MEDIAN;
}

char inputSkenario() {
    char s;
    std::cout << "  Pilih Skenario (A=Acak, B=Hampir Terurut, C=Terurut, D=Kontrol Seimbang, E=Kontrol Ekstrem): ";
    std::cin >> s;
    s = std::toupper(static_cast<unsigned char>(s));
    if (s < 'A' || s > 'E') s = 'A';
    return s;
}


void menuDemoBerbeda(const std::vector<Track>& pool) {
    std::cout << "\n=== demo program ===\n";


    int n1;
    std::cout << "\n[1] Konfigurasi untuk Quick Sort iteratif\n";
    std::cout << "  Masukkan jumlah track n (1..10000): ";
    std::cin >> n1;
    n1 = std::clamp(n1, 1, 10000);
    char s1 = inputSkenario();
    PivotStrategy p1 = inputPivot();


    int n2;
    std::cout << "\n[2] Konfigurasi untuk Quick Sort rekursif\n";
    std::cout << "  Masukkan jumlah track n (1..10000): ";
    std::cin >> n2;
    n2 = std::clamp(n2, 1, 10000);
    char s2 = inputSkenario();
    PivotStrategy p2 = inputPivot();


    auto data1 = buatSkenario(pool, n1, s1, 2026);
    auto res1 = ukurPerforma(data1, SortVersion::ITERATIF, p1, 7);
    quickSortIteratif(data1, p1, 2026);


    auto data2 = buatSkenario(pool, n2, s2, 2026);
    auto res2 = ukurPerforma(data2, SortVersion::REKURSIF, p2, 7);
    quickSortRekursif(data2, p2, 2026);

    std::cout << "\n--- hasil iteratif ---\n";
    std::cout << "  input        : n=" << n1 << ", " << namaSkenario(s1) << ", Pivot " << namaPivot(p1) << "\n";
    std::cout << "  waktu median : " << std::fixed << std::setprecision(4) << res1.median_ms << " ms (7 ulangan)\n";
    std::cout << "  perbandingan : " << res1.comparisons << "\n";
    std::cout << "  status urut  : " << (res1.sorted_ok ? "valid (Terurut menaik)" : "gagal") << "\n";
    tampilkanCuplikanTrack(data1);

    std::cout << "\n--- hasil rekursif ---\n";
    std::cout << "  input        : n=" << n2 << ", " << namaSkenario(s2) << ", pivot " << namaPivot(p2) << "\n";
    std::cout << "  waktu median : " << std::fixed << std::setprecision(4) << res2.median_ms << " ms (7 ulangan)\n";
    std::cout << "  perbandingan : " << res2.comparisons << "\n";
    std::cout << "  status urut  : " << (res2.sorted_ok ? "valid (Terurut menaik)" : "gagal") << "\n";
    tampilkanCuplikanTrack(data2);
}

void menuLimaInputAscending(const std::vector<Track>& pool) {
    std::cout << "\n=== perbandingan 5 input ascending ===\n";
    char s = inputSkenario();
    PivotStrategy p = inputPivot();

    int pilihMode;
    std::cout << "  gunakan 5 ukuran (100, 500, 1000, 5000, 10000)? (1=Ya, 2=Input Manual): ";
    std::cin >> pilihMode;

    std::vector<int> sizes = {100, 500, 1000, 5000, 10000};
    if (pilihMode == 2) {
        sizes.clear();
        std::cout << "  masukkan 5 ukuran n (maks 10000): ";
        for (int i = 0; i < 5; ++i) {
            int val;
            std::cin >> val;
            sizes.push_back(std::clamp(val, 1, 10000));
        }
        std::sort(sizes.begin(), sizes.end());
    }

    std::cout << "\nhasil (" << namaSkenario(s) << " | pivot: " << namaPivot(p) << " | median 7 ulangan)\n";
    std::cout << "--------------------------------------------------------------------------\n";
    std::cout << std::left << std::setw(10) << "ukuran n"
              << std::right << std::setw(16) << "iteratif (ms)"
              << std::setw(16) << "rekursif (ms)"
              << std::setw(16) << "perbandingan"
              << std::setw(12) << "status\n";
    std::cout << "--------------------------------------------------------------------------\n";

    double max_ms = 0.0001;
    std::vector<std::pair<int, std::pair<double, double>>> grafik;

    for (int n : sizes) {
        auto base = buatSkenario(pool, n, s, 2026);
        auto rIter = ukurPerforma(base, SortVersion::ITERATIF, p, 7);
        auto rRek  = ukurPerforma(base, SortVersion::REKURSIF, p, 7);

        max_ms = std::max({max_ms, rIter.median_ms, rRek.median_ms});
        grafik.push_back({n, {rIter.median_ms, rRek.median_ms}});

        std::cout << std::left << std::setw(10) << n
                  << std::right << std::fixed << std::setprecision(4)
                  << std::setw(16) << rIter.median_ms
                  << std::setw(16) << rRek.median_ms
                  << std::setw(16) << rIter.comparisons
                  << std::setw(12) << ((rIter.sorted_ok && rRek.sorted_ok) ? "VALID" : "GAGAL") << "\n";
    }
    std::cout << "--------------------------------------------------------------------------\n";


    std::cout << "\n[Visualisasi Relatif Running Time di Terminal]\n";
    for (const auto& item : grafik) {
        int barI = std::max(1, (int)std::round((item.second.first / max_ms) * 35));
        int barR = std::max(1, (int)std::round((item.second.second / max_ms) * 35));
        std::cout << "n=" << std::setw(5) << item.first << " | Iter: " << std::string(barI, '#')
                  << " (" << std::fixed << std::setprecision(4) << item.second.first << " ms)\n";
        std::cout << "        | Rek : " << std::string(barR, '=')
                  << " (" << std::fixed << std::setprecision(4) << item.second.second << " ms)\n";
    }
}


void menuTabelLaporanPDF(const std::vector<Track>& pool) {
    const int N = 10000;
    std::vector<std::pair<char, PivotStrategy>> configs = {
        {'A', PivotStrategy::AKHIR},  {'A', PivotStrategy::ACAK},  {'A', PivotStrategy::MEDIAN},
        {'B', PivotStrategy::AKHIR},  {'B', PivotStrategy::ACAK},  {'B', PivotStrategy::MEDIAN},
        {'C', PivotStrategy::AKHIR},  {'C', PivotStrategy::ACAK},  {'C', PivotStrategy::MEDIAN},
        {'D', PivotStrategy::MEDIAN},
        {'E', PivotStrategy::AKHIR}
    };

    std::cout << "\n=== TABEL 1 LAPORAN PDF: MEDIAN WAKTU & PERBANDINGAN (n = 10.000, 7 ULANGAN) ===\n";
    std::cout << "---------------------------------------------------------------------------------------\n";
    std::cout << std::left << std::setw(22) << "Skenario"
              << std::setw(14) << "Pivot"
              << std::right << std::setw(16) << "Iteratif (ms)"
              << std::setw(16) << "Rekursif (ms)"
              << std::setw(16) << "Banding\n";
    std::cout << "---------------------------------------------------------------------------------------\n";

    for (auto [sken, piv] : configs) {
        auto base = buatSkenario(pool, N, sken, 2026);
        auto rIter = ukurPerforma(base, SortVersion::ITERATIF, piv, 7);
        auto rRek  = ukurPerforma(base, SortVersion::REKURSIF, piv, 7);

        std::cout << std::left << std::setw(22) << namaSkenario(sken)
                  << std::setw(14) << namaPivot(piv)
                  << std::right << std::fixed << std::setprecision(4)
                  << std::setw(16) << rIter.median_ms
                  << std::setw(16) << rRek.median_ms
                  << std::setw(16) << rIter.comparisons << "\n";
    }
    std::cout << "---------------------------------------------------------------------------------------\n";


    std::cout << "\n=== RINGKASAN ANALISIS KOMPLEKSITAS ALGORITMA ===\n";
    std::cout << "  Terbaik (seimbang) : Theta(n log n)  | Ruang Tambahan: O(log n)\n";
    std::cout << "  Rata-rata          : Theta(n log n)  | Ruang Tambahan: O(log n)\n";
    std::cout << "  Terburuk           : Theta(n^2)      | (Terjadi pada C/E dengan Pivot Terakhir)\n";
}

int main() {
    std::cout << "Memuat pool 10.000 track Spotify (seed 2026)...\n";
    auto pool = muatAtauBuatPool("spotify-tracks-dataset-detailed.csv", 10000, 2026);


    auto warm = buatSkenario(pool, 1000, 'A', 2026);
    quickSortIteratif(warm, PivotStrategy::MEDIAN, 2026);
    quickSortRekursif(warm, PivotStrategy::MEDIAN, 2026);

    int pilihan = -1;
    while (pilihan != 0) {
        std::cout << "\n===========================================================\n";
        std::cout << "  Track spotify\n";
        std::cout << "===========================================================\n";
        std::cout << "  1. Demo\n";
        std::cout << "  2. Perbandingan 5 Input Terurut Ascending\n";
        std::cout << "  3. Tabel Benchmark\n";
        std::cout << "  0. Keluar\n";
        std::cout << "Pilih menu: ";
        std::cin >> pilihan;

        if (pilihan == 1) menuDemoBerbeda(pool);
        else if (pilihan == 2) menuLimaInputAscending(pool);
        else if (pilihan == 3) menuTabelLaporanPDF(pool);
    }

    std::cout << "Program selesai.\n";
    return 0;
}

#ifndef DEMOAKA_H_INCLUDED
#define DEMOAKA_H_INCLUDED

#include <vector>
#include <string>
#include <random>

struct Track {
    double danceability;
    std::string id;
    std::string judul;
    std::string artis;
};

enum class PivotStrategy {
    AKHIR,
    ACAK,
    MEDIAN
};

enum class SortVersion {
    ITERATIF,
    REKURSIF
};

struct BenchmarkResult {
    double median_ms;
    long long comparisons;
    bool sorted_ok;
};


std::vector<Track> muatAtauBuatPool(const std::string& csv_path, int n_sample = 10000, unsigned int seed = 2026);
std::vector<Track> buatSkenario(const std::vector<Track>& pool, int n, char skenario, unsigned int seed = 2026);


int pilihPivot(const std::vector<Track>& a, int l, int h, PivotStrategy pivot, std::mt19937& rng);
int partisiLomuto(std::vector<Track>& a, int l, int h, PivotStrategy pivot, std::mt19937& rng, long long& comparisons);

long long quickSortIteratif(std::vector<Track>& a, PivotStrategy pivot, unsigned int seed = 2026);
long long quickSortRekursif(std::vector<Track>& a, PivotStrategy pivot, unsigned int seed = 2026);


bool isSortedByScore(const std::vector<Track>& a);
BenchmarkResult ukurPerforma(const std::vector<Track>& base, SortVersion versi, PivotStrategy pivot, int repeats = 7);


std::string namaPivot(PivotStrategy p);
std::string namaSkenario(char s);

#endif

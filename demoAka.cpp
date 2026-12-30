#include "demoAka.h"
#include <algorithm>
#include <chrono>
#include <fstream>
#include <sstream>
#include <stack>
#include <cmath>
#include <iomanip>

std::vector<Track> muatAtauBuatPool(const std::string& csv_path, int n_sample, unsigned int seed) {
    std::vector<Track> pool;
    std::ifstream file(csv_path);


    if (file.is_open()) {
        std::string line;
        std::getline(file, line);
        while (std::getline(file, line) && (int)pool.size() < n_sample) {
            std::stringstream ss(line);
            std::string col;
            std::vector<std::string> cols;
            while (std::getline(ss, col, ',')) {
                cols.push_back(col);
            }

            if (cols.size() > 7) {
                try {
                    double score = std::stod(cols[7]);
                    if (score >= 0.0 && score <= 1.0) {
                        pool.push_back({score, cols[0], cols[3], cols[1]});
                    }
                } catch (...) {}
            }
        }
        file.close();
    }


    if ((int)pool.size() < n_sample) {
        pool.clear();
        pool.reserve(n_sample);
        std::mt19937 rng(seed);
        std::normal_distribution<double> dist(0.562, 0.165);

        for (int i = 0; i < n_sample; ++i) {
            double val = std::clamp(dist(rng), 0.0, 0.983);
            val = std::round(val * 1000.0) / 1000.0;
            pool.push_back({
                val,
                "TRK" + std::to_string(100000 + i),
                "Spotify Track #" + std::to_string(i + 1),
                "Artist " + std::to_string((i % 250) + 1)
            });
        }
    }
    return pool;
}

std::vector<Track> buatSkenario(const std::vector<Track>& pool, int n, char skenario, unsigned int seed) {
    std::mt19937 rng(seed);
    std::vector<Track> a;
    a.reserve(n);

    if (skenario == 'D' || skenario == 'E') {
        for (int i = 0; i < n; ++i) {
            double val = static_cast<double>(i + 1) / static_cast<double>(n + 1);
            std::string prefix(1, skenario);
            a.push_back({val, prefix + std::to_string(i), "Ctrl " + prefix + " " + std::to_string(i), "Synthetic"});
        }
        return a;
    }

    for (int i = 0; i < n && i < (int)pool.size(); ++i) {
        a.push_back(pool[i]);
    }

    if (skenario == 'A') {

        for (int i = (int)a.size() - 1; i > 0; --i) {
            std::uniform_int_distribution<int> dist(0, i);
            int j = dist(rng);
            std::swap(a[i], a[j]);
        }
    } else if (skenario == 'B' || skenario == 'C') {

        std::sort(a.begin(), a.end(), [](const Track& x, const Track& y) {
            return x.danceability < y.danceability;
        });

        if (skenario == 'B' && n > 1) {
            int swaps = n / 20;
            std::uniform_int_distribution<int> dist_x(0, n - 1);
            std::uniform_int_distribution<int> dist_off(0, n - 2);
            for (int k = 0; k < swaps; ++k) {
                int x = dist_x(rng);
                int y = (x + 1 + dist_off(rng)) % n;
                std::swap(a[x], a[y]);
            }
        }
    }
    return a;
}

int pilihPivot(const std::vector<Track>& a, int l, int h, PivotStrategy pivot, std::mt19937& rng) {
    if (pivot == PivotStrategy::AKHIR) {
        return h;
    }
    if (pivot == PivotStrategy::ACAK) {
        std::uniform_int_distribution<int> dist(l, h);
        return dist(rng);
    }

    int m = l + ((h - l) >> 1);
    double x = a[l].danceability;
    double y = a[m].danceability;
    double z = a[h].danceability;

    if (x < y) {
        return (y < z) ? m : ((x < z) ? h : l);
    }
    return (x < z) ? l : ((y < z) ? h : m);
}

int partisiLomuto(std::vector<Track>& a, int l, int h, PivotStrategy pivot, std::mt19937& rng, long long& comparisons) {
    int p = pilihPivot(a, l, h, pivot, rng);
    if (p != h) {
        std::swap(a[p], a[h]);
    }
    double pivot_val = a[h].danceability;
    int i = l;
    comparisons += (h - l);

    for (int j = l; j < h; ++j) {
        if (a[j].danceability <= pivot_val) {
            if (i != j) {
                std::swap(a[i], a[j]);
            }
            ++i;
        }
    }
    if (i != h) {
        std::swap(a[i], a[h]);
    }
    return i;
}

long long quickSortIteratif(std::vector<Track>& a, PivotStrategy pivot, unsigned int seed) {
    long long comparisons = 0;
    if (a.size() <= 1) return comparisons;

    std::mt19937 rng(seed);
    std::stack<std::pair<int, int>> st;
    st.push({0, (int)a.size() - 1});

    while (!st.empty()) {
        auto [l, h] = st.top();
        st.pop();

        while (l < h) {
            int q = partisiLomuto(a, l, h, pivot, rng, comparisons);

            if ((q - l) < (h - q)) {
                if (q + 1 < h) st.push({q + 1, h});
                h = q - 1;
            } else {
                if (l < q - 1) st.push({l, q - 1});
                l = q + 1;
            }
        }
    }
    return comparisons;
}

static void quickSortRekursifHelper(std::vector<Track>& a, int l, int h, PivotStrategy pivot, std::mt19937& rng, long long& comparisons) {
    while (l < h) {
        int q = partisiLomuto(a, l, h, pivot, rng, comparisons);

        if ((q - l) < (h - q)) {
            quickSortRekursifHelper(a, l, q - 1, pivot, rng, comparisons);
            l = q + 1;
        } else {
            quickSortRekursifHelper(a, q + 1, h, pivot, rng, comparisons);
            h = q - 1;
        }
    }
}

long long quickSortRekursif(std::vector<Track>& a, PivotStrategy pivot, unsigned int seed) {
    long long comparisons = 0;
    if (a.size() <= 1) return comparisons;

    std::mt19937 rng(seed);
    quickSortRekursifHelper(a, 0, (int)a.size() - 1, pivot, rng, comparisons);
    return comparisons;
}

bool isSortedByScore(const std::vector<Track>& a) {
    for (size_t i = 0; i + 1 < a.size(); ++i) {
        if (a[i].danceability > a[i + 1].danceability) return false;
    }
    return true;
}

BenchmarkResult ukurPerforma(const std::vector<Track>& base, SortVersion versi, PivotStrategy pivot, int repeats) {
    std::vector<double> times_ms;
    times_ms.reserve(repeats);
    long long last_comps = 0;
    bool all_ok = true;

    for (int r = 0; r < repeats; ++r) {
        std::vector<Track> salinan = base;
        auto t0 = std::chrono::high_resolution_clock::now();

        long long c = (versi == SortVersion::ITERATIF)
            ? quickSortIteratif(salinan, pivot, 2026 + r)
            : quickSortRekursif(salinan, pivot, 2026 + r);

        auto t1 = std::chrono::high_resolution_clock::now();
        double dt = std::chrono::duration<double, std::milli>(t1 - t0).count();

        times_ms.push_back(dt);
        last_comps = c;
        if (!isSortedByScore(salinan)) all_ok = false;
    }

    std::sort(times_ms.begin(), times_ms.end());
    double median = times_ms[repeats / 2];
    return {median, last_comps, all_ok};
}

std::string namaPivot(PivotStrategy p) {
    switch (p) {
        case PivotStrategy::AKHIR:  return "Terakhir";
        case PivotStrategy::ACAK:   return "Acak";
        case PivotStrategy::MEDIAN: return "Median tiga";
    }
    return "-";
}

std::string namaSkenario(char s) {
    switch (s) {
        case 'A': return "A: Acak";
        case 'B': return "B: Hampir terurut";
        case 'C': return "C: Terurut";
        case 'D': return "D: Kontrol seimbang";
        case 'E': return "E: Kontrol ekstrem";
    }
    return "-";
}

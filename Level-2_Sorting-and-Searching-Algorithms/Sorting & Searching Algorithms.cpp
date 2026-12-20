#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <algorithm>
#include <iomanip>

using namespace std;

namespace bench_suite {

    struct RunMetrics {
        double elapsedUs = 0.0;
        long long comparisons = 0;
        long long swaps = 0;
    };

    void showPreview(const vector<int>& series) {
        if (series.size() > 40) {
            cout << "[Preview 12/" << series.size() << "]: ";
            for (size_t k = 0; k < 12; ++k) {
                cout << series[k] << ' ';
            }
            cout << "...\n";
            return;
        }

        for (int val : series) {
            cout << val << ' ';
        }
        cout << '\n';
    }

    RunMetrics runExchangeSweep(vector<int>& series) {
        RunMetrics metrics{};
        auto startTime = chrono::steady_clock::now();

        size_t total = series.size();
        for (size_t round = 0; round < total; ++round) {
            size_t lastPivot = 0;
            for (size_t pos = 1; pos < total - round; ++pos) {
                ++metrics.comparisons;
                if (series[pos - 1] > series[pos]) {
                    swap(series[pos - 1], series[pos]);
                    ++metrics.swaps;
                    lastPivot = pos;
                }
            }
            if (lastPivot == 0) {
                break;
            }
        }

        auto endTime = chrono::steady_clock::now();
        metrics.elapsedUs = chrono::duration<double, micro>(endTime - startTime).count();
        return metrics;
    }

    int splitSegment(vector<int>& series, int leftBound, int rightBound, RunMetrics& metrics) {
        int midIdx = leftBound + (rightBound - leftBound) / 2;
        if (series[midIdx] < series[rightBound]) {
            swap(series[midIdx], series[rightBound]);
            ++metrics.swaps;
        }

        int anchor = series[rightBound];
        int cursor = leftBound;
        for (int scan = leftBound; scan < rightBound; ++scan) {
            ++metrics.comparisons;
            if (series[scan] < anchor) {
                swap(series[cursor], series[scan]);
                ++metrics.swaps;
                ++cursor;
            }
        }
        swap(series[cursor], series[rightBound]);
        ++metrics.swaps;
        return cursor;
    }

    void sortSpan(vector<int>& series, int leftBound, int rightBound, RunMetrics& metrics) {
        while (leftBound < rightBound) {
            int cut = splitSegment(series, leftBound, rightBound, metrics);
            if (cut - leftBound < rightBound - cut) {
                sortSpan(series, leftBound, cut - 1, metrics);
                leftBound = cut + 1;
            }
            else {
                sortSpan(series, cut + 1, rightBound, metrics);
                rightBound = cut - 1;
            }
        }
    }

    RunMetrics runSpanSort(vector<int>& series) {
        RunMetrics metrics{};
        auto startTime = chrono::steady_clock::now();

        if (!series.empty()) {
            sortSpan(series, 0, static_cast<int>(series.size()) - 1, metrics);
        }

        auto endTime = chrono::steady_clock::now();
        metrics.elapsedUs = chrono::duration<double, micro>(endTime - startTime).count();
        return metrics;
    }

    int scanLinear(const vector<int>& series, int needle, long long& steps) {
        steps = 0;
        for (size_t i = 0; i < series.size(); ++i) {
            ++steps;
            if (series[i] == needle) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }

    int scanHalving(const vector<int>& series, int needle, long long& steps) {
        steps = 0;
        int low = 0;
        int high = static_cast<int>(series.size()) - 1;

        while (low <= high) {
            ++steps;
            int mid = low + (high - low) / 2;
            if (series[mid] == needle) {
                return mid;
            }
            if (series[mid] < needle) {
                low = mid + 1;
            }
            else {
                high = mid - 1;
            }
        }
        return -1;
    }

    vector<int> makeSeries(size_t count, int floorVal, int ceilVal) {
        static mt19937_64 rng{ random_device{}() };
        uniform_int_distribution<int> dist(floorVal, ceilVal);
        vector<int> out(count);
        for (int& cell : out) {
            cell = dist(rng);
        }
        return out;
    }

    void dropTail() {
        cin.clear();
        cin.ignore(100000, '\n');
    }

}

int main() {
    using namespace bench_suite;

    vector<int> pool;
    int action = 0;

    while (true) {
        cout << "\n[Order & Lookup Lab]\n"
            << "1. Manual input\n"
            << "2. Random fill\n"
            << "3. Show buffer\n"
            << "4. Compare sweep vs span sort\n"
            << "5. Compare linear vs halving lookup\n"
            << "0. Quit\n> ";

        if (!(cin >> action)) {
            dropTail();
            continue;
        }
        if (action == 0) break;

        if (action == 1) {
            size_t count = 0;
            cout << "Size: ";
            if (!(cin >> count) || count == 0) { dropTail(); continue; }
            pool.resize(count);
            for (size_t i = 0; i < count; ++i) {
                cin >> pool[i];
            }
        }
        else if (action == 2) {
            size_t count = 0;
            cout << "Size: ";
            if (!(cin >> count) || count == 0) { dropTail(); continue; }
            pool = makeSeries(count, 1, 50000);
        }
        else if (action == 3) {
            showPreview(pool);
        }
        else if (action == 4) {
            if (pool.empty()) continue;
            auto copySweep = pool;
            auto copySpan = pool;

            auto mSweep = runExchangeSweep(copySweep);
            auto mSpan = runSpanSort(copySpan);
            pool = copySpan;

            cout << fixed << setprecision(2)
                << "Sweep: " << mSweep.elapsedUs << " us | cmp=" << mSweep.comparisons << " | swp=" << mSweep.swaps << '\n'
                << "Span:  " << mSpan.elapsedUs << " us | cmp=" << mSpan.comparisons << " | swp=" << mSpan.swaps << '\n';
        }
        else if (action == 5) {
            if (pool.empty()) continue;
            int target = 0;
            cout << "Target: ";
            if (!(cin >> target)) { dropTail(); continue; }

            auto ordered = pool;
            sort(ordered.begin(), ordered.end());

            long long linSteps = 0;
            long long halfSteps = 0;
            int idxLin = scanLinear(ordered, target, linSteps);
            int idxHalf = scanHalving(ordered, target, halfSteps);

            cout << "Linear:  idx=" << idxLin << " steps=" << linSteps << '\n'
                << "Halving: idx=" << idxHalf << " steps=" << halfSteps << '\n';
        }
    }

    return 0;
}

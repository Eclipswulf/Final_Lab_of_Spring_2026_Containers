#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>
#include <cctype>

using std::cin;
using std::cout;
using std::cerr;
using std::string;
using std::vector;

static void PrintVector(const vector<int>& v) {
    for (size_t i = 0; i < v.size(); ++i) {
        if (i) cout << ' ';
        cout << v[i];
    }
    cout << '\n';
}

static vector<int> ParseIntsFromLine(const string& line) {
    vector<int> out;

    const auto is_digit = [](unsigned char c) { return std::isdigit(c) != 0; };

    const int n = static_cast<int>(line.size());
    int i = 0;
    while (i < n) {
        while (i < n) {
            const unsigned char c = static_cast<unsigned char>(line[i]);
            if (is_digit(c)) break;
            if (c == '-' && i + 1 < n && is_digit(static_cast<unsigned char>(line[i + 1]))) break;
            ++i;
        }
        if (i >= n) break;

        int sign = 1;
        if (line[i] == '-') {
            sign = -1;
            ++i;
        }

        long long value = 0;
        while (i < n && is_digit(static_cast<unsigned char>(line[i]))) {
            value = value * 10 + (line[i] - '0');
            ++i;
        }

        out.push_back(static_cast<int>(sign * value));
    }

    return out;
}

static int Partition(vector<int>& numbers, int lowIndex, int highIndex) {
    const int mid = lowIndex + (highIndex - lowIndex) / 2;
    const int pivot = numbers[mid];

    int i = lowIndex - 1;
    int j = highIndex + 1;

    while (true) {
        do {
            ++i;
        } while (numbers[i] < pivot);

        do {
            --j;
        } while (numbers[j] > pivot);

        if (i >= j) {
            return j;
        }

        std::swap(numbers[i], numbers[j]);
    }
}

static void Quicksort(vector<int>& numbers, int lowIndex, int highIndex) {
    if (lowIndex >= highIndex) {
        return;
    }

    const int leftHigh = Partition(numbers, lowIndex, highIndex);
#ifdef QS_DEBUG
    cerr << "Partition(" << lowIndex << "," << highIndex << ") -> " << leftHigh << "\n";
#endif
    PrintVector(numbers);

    Quicksort(numbers, lowIndex, leftHigh);
    Quicksort(numbers, leftHigh + 1, highIndex);
}

int main() {
    string line;
    if (!std::getline(cin, line)) {
        return 0;
    }

    vector<int> numbers = ParseIntsFromLine(line);

#ifdef QS_DEBUG
    cerr << "Parsed " << numbers.size() << " numbers\n";
#endif
    if (numbers.empty()) {
        return 0;
    }

    Quicksort(numbers, 0, static_cast<int>(numbers.size()) - 1);
    return 0;
}

#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <utility>
#include <algorithm>

long long multiply_ids(std::vector<int> &ids, int n, bool least) {
    int max_count = 0;
    long long result = 1;
    std::unordered_map<int, int> ids_count {};

    for (const auto i : ids) {
        ids_count[i] += 1;
        max_count = std::max(max_count, ids_count[i]);
    }

    std::vector<std::vector<int>> buckets(max_count);

    // put each id to the "bucket" representing its count (or reverse in case of "least")
    for (const auto i : ids_count) {
        if (least) {
            buckets[max_count-i.second].push_back(i.first);
        } else {
            buckets[i.second-1].push_back(i.first);
        }
    }

    for (int i = 0; i < n; ++i) {
        while (buckets.back().empty()) {
            buckets.pop_back();
        }

        result *= buckets.back().back();
        buckets.back().pop_back();
    }

    return result;
}

int main() {
    std::vector<int> ids {};

    {
        std::string input_file_path = "./input.txt";
        std::ifstream input_file(input_file_path);
        if (!input_file.is_open()) {
            std::cerr << "failed to open input file (at '" << input_file_path << "'), does it exist?\n";
            return 1;
        }

        int id;
        while (input_file >> id) {
            ids.push_back(id);
        }

        if (!input_file.eof()) {
            std::cerr << "tried to parse invalid number or value outside the int range\n";
            return 1;
        }
    }

    // set "least" (3rd argument of multiply_ids) to `false` for part one, `true` for part two
    long long result = multiply_ids(ids, 3, true);

    std::cout << result << "\n";

    return 0;
}

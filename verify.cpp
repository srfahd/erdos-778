// Verify local blue K5 certificates. C++17, no third-party dependencies.
#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using Mask = std::uint64_t;
using Family = std::vector<Mask>;
using State = std::pair<int, Family>;

int size_of(Mask x) { return __builtin_popcountll(x); }
int index_of(Mask bit) { return __builtin_ctzll(bit); }
Mask bit_at(int i) { return Mask(1) << i; }

void require(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

// Renumber the remaining edges. The rule only affects the order of the
// certificate. A noncanonical order for isomorphic states is harmless.
void normalize(Family& rows) {
    for (int pass = 0; pass < 2; ++pass) {
        std::array<std::array<int, 11>, 64> counts{};
        Mask used = 0;
        for (Mask row : rows) {
            used |= row;
            for (Mask t = row; t; t &= t-1)
                ++counts[index_of(t)][size_of(row)];
        }
        std::vector<int> ids;
        for (Mask t = used; t; t &= t-1) ids.push_back(index_of(t));
        std::stable_sort(ids.begin(), ids.end(), [&](int a, int b) {
            return counts[a] > counts[b];
        });
        std::array<Mask, 64> image{};
        for (int i = 0; i < int(ids.size()); ++i) image[ids[i]] = bit_at(i);
        for (Mask& row : rows) {
            Mask result = 0;
            for (Mask t = row; t; t &= t-1) result |= image[index_of(t)];
            row = result;
        }
        std::sort(rows.begin(), rows.end());
        rows.erase(std::unique(rows.begin(), rows.end()), rows.end());
    }
}

struct Checker {
    std::ifstream input;
    std::map<State, int> proved;
    std::uint64_t replies = 0;

    explicit Checker(const std::string& path) : input(path) {
        if (!input) throw std::runtime_error("Cannot open " + path);
    }

    Mask read_edge() {
        static const std::string alphabet =
            "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
        char ch;
        require(bool(input >> ch), "Truncated certificate");
        auto i = alphabet.find(ch);
        require(i < alphabet.size(), "Invalid character");
        return bit_at(int(i));
    }

    // Bound the blue turns used minus the intervening local red moves.
    int verify(int turns, Family rows) {
        require(turns >= 1 && !rows.empty(), "No remaining target or turn");
        for (Mask row : rows)
            if (size_of(row) <= 2) return 1;  // Finish now.
        require(turns >= 2, "Unfinished last turn");
        normalize(rows);
        State state{turns, rows};
        auto found = proved.find(state);
        if (found != proved.end()) return found->second;  // Exact equality only.
        Mask available = 0;
        for (Mask row : rows) available |= row;
        Mask first = read_edge();
        Mask second = read_edge();
        require(first != second && (available & first) && (available & second),
                "Illegal blue pair");
        Family next;
        Mask choices = 0;
        Mask must_hit = ~Mask(0);
        for (Mask row : rows) {
            Mask left = row & ~(first | second);
            if (size_of(left) > 2*(turns-1)) continue;
            next.push_back(left);
            choices |= left;
            if (size_of(left) <= 2) must_hit &= left;
        }
        require(!next.empty(), "All targets lost");
        // A red move outside this intersection leaves an immediate win
        // or, if there are no threats, is dominated by a move in the union.
        const bool threat = must_hit != ~Mask(0);
        int pass_cost = threat ? 2 : turns;
        int worst = 1;
        for (Mask t = choices & must_hit; t; t &= t-1) {
            Mask red = t & -t;
            Family child;
            for (Mask row : next)
                if (!(row & red)) child.push_back(row);
            ++replies;
            int cost = verify(turns-1, std::move(child));
            // A pass can be played as a fictitious reply when there is
            // no immediate threat. The current blue turn then costs one.
            if (!threat) pass_cost = std::min(pass_cost, 1 + cost);
            worst = std::max(worst, cost);
        }
        int bound = std::max(pass_cost, worst);
        proved.emplace(std::move(state), bound);  // After all children passed.
        return bound;
    }
};

void check(int n, int matching, int turns, int max_gap) {
    Checker checker("certificates/k" + std::to_string(n) + ".txt");
    Mask edge[11][11]{};
    int label = 0;
    for (int i = 0; i < n; ++i)
        for (int j = i+1; j < n; ++j) edge[i][j] = bit_at(label++);
    Mask missing = 0;
    for (int i = 0; i < matching; ++i) missing |= edge[2*i][2*i+1];
    Family targets;
    for (Mask s = 0; s < bit_at(n); ++s) {
        if (size_of(s) != 5) continue;
        Mask row = 0;
        for (int i = 0; i < n; ++i)
            for (int j = i+1; j < n; ++j)
                if ((s & bit_at(i)) && (s & bit_at(j))) row |= edge[i][j];
        if (!(row & missing)) targets.push_back(row);
    }
    int gap = checker.verify(turns, targets);
    require(gap <= max_gap, "Insufficient bound on blue turns minus local replies");
    std::cout << "Blue turns minus local replies at most " << gap << "\n";
    checker.input >> std::ws;
    require(checker.input.eof(), "Extra certificate data");
    std::cout << "Order " << n << ", " << targets.size() << " targets, "
              << checker.proved.size() << " blue decisions, "
              << checker.replies << " red replies checked\n";
}

int main() try {
    check(9, 1, 9, 5);
    check(10, 3, 8, 5);
    check(11, 5, 8, 6);
} catch (const std::exception& error) {
    std::cerr << "Certificate rejected: " << error.what() << "\n";
    return 1;
}

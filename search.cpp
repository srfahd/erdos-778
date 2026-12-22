// Optional heuristic search for the local blue K5 certificates (C++17).
// Example: ./search 9 > k9.txt
//
// The fingerprints can collide, and pruning can miss winning lines. Neither
// success nor failure here proves a result. Only the independent verify.cpp
// checks the emitted strategy against every required red reply.
#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <set>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

using Mask = std::uint64_t;
using Family = std::vector<Mask>;  // A row lists the edges still needed for a K5.
using Moves = std::vector<std::pair<int, Mask>>;  // (-score, move)

constexpr int beam = 800;
constexpr int weight[] = {65536, 46341, 32768, 23171, 16384, 11586,
                           8192,  5793,  4096,  2897,  2048};
constexpr char alphabet[] =
    "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";

int size_of(Mask x) { return __builtin_popcountll(x); }
int index_of(Mask x) { return __builtin_ctzll(x); }
Mask low_bit(Mask x) { return x & -x; }
Mask bit_at(int i) { return Mask(1) << i; }

Mask mix(Mask x) {
    x ^= x >> 29;
    x *= 0x5ff1738474367bbdULL;
    x ^= x >> 30;
    x *= 0x369dea0f31a53f85ULL;
    return x ^ (x >> 31);
}

// Two rounds of hashing the row-edge incidences, plus a summary of pairwise
// row intersections. Equal fingerprints need not mean equivalent positions.
Mask fingerprint(const Family& rows, Mask used) {
    Mask edge[64]{};
    Mask row[462];  // At most C(11,5) targets. No step adds rows.
    Mask total = 0;
    for (std::size_t i = 0; i < rows.size(); ++i)
        row[i] = mix(size_of(rows[i]));
    for (int pass = 0; pass < 2; ++pass) {
        for (std::size_t i = 0; i < rows.size(); ++i)
            for (Mask t = rows[i]; t; t &= t-1)
                edge[index_of(t)] += row[i];
        for (Mask t = used; t; t &= t-1)
            edge[index_of(t)] = mix(edge[index_of(t)]);
        for (std::size_t i = 0; i < rows.size(); ++i) {
            Mask sum = row[i];
            for (Mask t = rows[i]; t; t &= t-1) sum += edge[index_of(t)];
            row[i] = mix(sum);
            total += row[i];
        }
    }
    Mask overlaps = 0;
    for (std::size_t i = 0; i < rows.size(); ++i) {
        for (std::size_t j = 0; j < i; ++j) {
            int a = size_of(rows[i]), b = size_of(rows[j]);
            overlaps += mix(144 * std::min(a, b) + 12 * std::max(a, b)
                            + size_of(rows[i] & rows[j]));
        }
    }
    return mix(total) ^ mix(overlaps);
}

// Favor pairs that occur in many small targets. In the search phase only,
// skip edges with a repeated incidence hash within each loop over candidates.
Moves blue_moves(const Family& rows, Mask used, bool prune) {
    int score[64]{}, shared[64][64]{};
    Mask column[64]{};
    Mask label = 0;
    for (Mask row : rows) {
        int w = weight[size_of(row)];
        Mask hash = mix(++label);
        for (Mask a = row; a; a &= a-1) {
            int i = index_of(a);
            score[i] += w;
            column[i] += hash;
            for (Mask b = a & (a-1); b; b &= b-1)
                shared[i][index_of(b)] += w;
        }
    }
    auto repeated = [&](Mask earlier, int i) {
        for (Mask t = earlier; t; t &= t-1)
            if (column[index_of(t)] == column[i]) return true;
        return false;
    };
    Moves moves;
    for (Mask a = used; a; a &= a-1) {
        int i = index_of(a);
        if (prune && repeated(used ^ a, i)) continue;
        Mask rest = a & (a-1);
        for (Mask b = rest; b; b &= b-1) {
            int j = index_of(b);
            if (prune && repeated(rest ^ b, j)) continue;
            int value = score[i] + score[j] + shared[i][j] / 2;
            moves.emplace_back(-value, low_bit(a) | low_bit(b));
        }
    }
    std::sort(moves.begin(), moves.end());
    return moves;
}

// Red must hit all targets that blue could finish on the next turn.
// If there are none, consider every edge still used by a reachable target.
struct Replies {
    Family rows;
    Mask choices = 0;

    Replies(const Family& before, Mask pair, int turns_left) {
        rows.reserve(before.size());
        Mask must_hit = ~Mask(0);
        for (Mask row : before) {
            Mask left = row & ~pair;
            if (size_of(left) > 2 * turns_left) continue;
            if (size_of(left) <= 2) must_hit &= left;
            choices |= left;
            rows.push_back(left);
        }
        choices &= must_hit;
    }

    Family after(Mask red) const {
        Family child;
        child.reserve(rows.size());
        for (Mask row : rows)
            if (!(row & red)) child.push_back(row);
        return child;
    }
};

// The certificate uses two stable passes to assign edge labels. This order
// is deterministic but need not identify all isomorphic positions.
Mask normalize(Family& rows) {
    Mask used = 0;
    for (int pass = 0; pass < 2; ++pass) {
        std::array<std::array<int, 11>, 64> counts{};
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
        Mask image[64]{};
        for (int i = 0; i < int(ids.size()); ++i) image[ids[i]] = bit_at(i);
        used = 0;
        for (Mask& row : rows) {
            Mask result = 0;
            for (Mask t = row; t; t &= t-1) result |= image[index_of(t)];
            row = result;
            used |= row;
        }
        std::sort(rows.begin(), rows.end());
        rows.erase(std::unique(rows.begin(), rows.end()), rows.end());
    }
    return used;
}

struct Search {
    std::unordered_map<Mask, bool> memo[10];  // Indexed by remaining blue turns.
    std::set<std::pair<int, Family>> emitted;
    std::string encoded;

    bool blue(const Family& rows, int turns) {
        if (rows.size() < 2 || turns <= 1) return false;
        int total = 0;
        Mask used = 0;
        for (Mask row : rows) {
            if (size_of(row) <= 2) return true;
            total += weight[size_of(row)];
            used |= row;
        }
        if (total < 32768) return false;
        Mask key = fingerprint(rows, used);
        auto& cache = memo[turns];
        auto found = cache.find(key);
        if (found != cache.end()) return found->second;

        Moves moves = blue_moves(rows, used, true);
        if (turns >= 4 && moves.size() > beam) moves.resize(beam);
        for (auto [score, pair] : moves) {
            if (red(Replies(rows, pair, turns-1), turns-1))
                return cache[key] = true;
        }
        return cache[key] = false;
    }

    bool red(const Replies& replies, int turns) {
        if (replies.rows.empty()) return false;
        if (!replies.choices) return true;
        if (replies.rows.size() < 2 || turns <= 1) return false;

        // Try the most damaging red moves first. The weight cutoff, like
        // the beam and hash caches, is used only to guide discovery.
        int score[64]{}, total = 0;
        for (Mask row : replies.rows) {
            int w = weight[size_of(row)];
            total += w;
            for (Mask t = row; t; t &= t-1) score[index_of(t)] += w;
        }
        Moves moves;
        for (Mask t = replies.choices; t; t &= t-1)
            moves.emplace_back(-score[index_of(t)], low_bit(t));
        std::sort(moves.begin(), moves.end());
        if (total + moves.front().first < 32768) return false;
        for (auto [value, edge] : moves)
            if (!blue(replies.after(edge), turns)) return false;
        return true;
    }

    // Reconstruct in the verifier's traversal order. Reuse an emitted
    // decision only for an exact match of the turn count and normalized rows.
    bool emit(Family rows, int turns) {
        for (Mask row : rows)
            if (size_of(row) <= 2) return true;
        if (turns <= 1) return false;
        Mask used = normalize(rows);
        if (emitted.count({turns, rows})) return true;
        for (auto [score, pair] : blue_moves(rows, used, false)) {
            Replies replies(rows, pair, turns-1);
            if (!red(replies, turns-1)) continue;
            encoded += alphabet[index_of(pair)];
            encoded += alphabet[index_of(pair & (pair-1))];
            for (Mask t = replies.choices; t; t &= t-1)
                if (!emit(replies.after(low_bit(t)), turns-1)) return false;
            emitted.emplace(turns, std::move(rows));
            return true;
        }
        return false;
    }
};

Family initial_targets(int n, int matching) {
    Mask edge[11][11]{};
    int label = 0;
    for (int i = 0; i < n; ++i)
        for (int j = i+1; j < n; ++j) edge[i][j] = bit_at(label++);
    Mask missing = 0;
    for (int i = 0; i < matching; ++i) missing |= edge[2*i][2*i+1];
    Family rows;
    for (Mask s = 0; s < bit_at(n); ++s) {
        if (size_of(s) != 5) continue;
        Mask row = 0;
        for (int i = 0; i < n; ++i)
            for (int j = i+1; j < n; ++j)
                if ((s & bit_at(i)) && (s & bit_at(j))) row |= edge[i][j];
        if (!(row & missing)) rows.push_back(row);
    }
    return rows;
}

int main(int argc, char** argv) {
    std::string_view arg = argc == 2 ? argv[1] : "";
    if (arg != "9" && arg != "10" && arg != "11") {
        std::cerr << "Usage: " << argv[0] << " {9|10|11}\n";
        return 2;
    }
    int n = arg == "9" ? 9 : arg == "10" ? 10 : 11;
    int turns = n == 9 ? 9 : 8;
    Family rows = initial_targets(n, 2 * (n-9) + 1);
    Search search;
    if (!search.blue(rows, turns) || !search.emit(rows, turns)) {
        std::cerr << "Heuristic search could not construct a certificate.\n";
        return 1;
    }
    for (std::size_t i = 0; i < search.encoded.size(); i += 100)
        std::cout << search.encoded.substr(i, 100) << '\n';
    std::cerr << search.emitted.size() << " blue decisions\n";
}

#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;

__attribute__((target("popcnt")))
ll countSubgrids(const uint64_t *grid, int n, int words) {
    ll ans = 0;
    rep(r1, 0, n) {
        const uint64_t *row1 = grid + size_t(r1) * words;
        rep(r2, r1 + 1, n) {
            const uint64_t *row2 = grid + size_t(r2) * words;
            int common = 0;
            rep(w, 0, words) {
                common += __builtin_popcountll(row1[w] & row2[w]);
            }
            ans += ll(common) * (common - 1) / 2;
        }
    }
    return ans;
}

int main() {
    fastio;
    int n;
    cin >> n;

    int words = (n + 63) >> 6;
    vector<uint64_t> grid(size_t(n) * words, 0);

    rep(r, 0, n) {
        string s;
        cin >> s;
        uint64_t *row = grid.data() + size_t(r) * words;
        rep(c, 0, n) {
            if (s[c] == '1') row[c >> 6] |= (1ULL << (c & 63));
        }
    }

    cout << countSubgrids(grid.data(), n, words) << '\n';
    return 0;
}

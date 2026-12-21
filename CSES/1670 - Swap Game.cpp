#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (b) - 1; i >= (a); --i)
#define all(x) begin(x), end(x)
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

static int8_t dist_arr[362880];

static inline int encode(uint64_t s) {
    int code = 0;
    int mask = 0;
    rep(i, 0, 8) {
        int v = (int)((s >> (i * 4)) & 15ULL);
        int smaller = v - __builtin_popcount(mask & ((1 << v) - 1));
        code = code * (9 - i) + smaller;
        mask |= 1 << v;
    }
    return code;
}

static inline uint64_t swap_cells(uint64_t s, int a, int b) {
    uint64_t va = (s >> (a * 4)) & 15ULL;
    uint64_t vb = (s >> (b * 4)) & 15ULL;
    uint64_t diff = va ^ vb;
    return s ^ (diff << (a * 4)) ^ (diff << (b * 4));
}

int main() {
    fastio;
    uint64_t start = 0, target = 0;
    rep(i, 0, 9) {
        int v;
        cin >> v;
        start |= uint64_t(v - 1) << (i * 4);
        target |= uint64_t(i) << (i * 4);
    }
    if (start == target) {
        cout << 0 << '\n';
        return 0;
    }

    static constexpr int edges[12][2] = {
        {0, 1}, {1, 2}, {3, 4}, {4, 5}, {6, 7}, {7, 8},
        {0, 3}, {1, 4}, {2, 5}, {3, 6}, {4, 7}, {5, 8}
    };

    dist_arr[encode(start)] = 1;
    dist_arr[encode(target)] = -1;

    vector<uint64_t> q1 = {start}, q2 = {target}, nxt;
    int d1 = 1, d2 = 1;

    while (!q1.empty() && !q2.empty()) {
        nxt.clear();
        if (sz(q1) <= sz(q2)) {
            for (uint64_t s : q1) {
                rep(e, 0, 12) {
                    uint64_t ns = swap_cells(s, edges[e][0], edges[e][1]);
                    int id = encode(ns);
                    int8_t d = dist_arr[id];
                    if (d < 0) {
                        cout << d1 - d - 1 << '\n';
                        return 0;
                    }
                    if (d == 0) {
                        dist_arr[id] = (int8_t)(d1 + 1);
                        nxt.pb(ns);
                    }
                }
            }
            q1.swap(nxt);
            ++d1;
        } else {
            for (uint64_t s : q2) {
                rep(e, 0, 12) {
                    uint64_t ns = swap_cells(s, edges[e][0], edges[e][1]);
                    int id = encode(ns);
                    int8_t d = dist_arr[id];
                    if (d > 0) {
                        cout << d2 + d - 1 << '\n';
                        return 0;
                    }
                    if (d == 0) {
                        dist_arr[id] = (int8_t)(-(d2 + 1));
                        nxt.pb(ns);
                    }
                }
            }
            q2.swap(nxt);
            ++d2;
        }
    }
    return 0;
}

#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)

__attribute__((target("popcnt")))
int minHamming(const uint32_t *masks, int n, int k) {
    int ans = k;
    rep(i, 0, n) {
        uint32_t mi = masks[i];
        rep(j, i + 1, n) {
            int d = __builtin_popcount(mi ^ masks[j]);
            if (d < ans) {
                ans = d;
                if (ans == 0) return 0;
            }
        }
    }
    return ans;
}

int main() {
    fastio;
    int n, k;
    cin >> n >> k;

    vector<uint32_t> masks(n, 0);
    rep(i, 0, n) {
        string s;
        cin >> s;
        uint32_t m = 0;
        for (char c : s) {
            m = (m << 1) | uint32_t(c - '0');
        }
        masks[i] = m;
    }

    cout << minHamming(masks.data(), n, k) << '\n';
    return 0;
}

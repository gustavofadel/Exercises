#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
#define sz(x) (int)(x).size()

int main() {
    fastio;
    int n, k;
    cin >> n >> k;

    vector<vector<vector<uint16_t>>> rowsByChar(k, vector<vector<uint16_t>>(n));
    rep(r, 0, n) {
        string s;
        cin >> s;
        rep(c, 0, n) {
            rowsByChar[s[c] - 'A'][r].pb(uint16_t(c));
        }
    }

    int words = (n + 63) >> 6;
    vector<uint64_t> seen(size_t(n) * words, 0);
    vector<uint64_t> rowBits(words, 0);

    rep(ch, 0, k) {
        fill(seen.begin(), seen.end(), 0ULL);
        bool found = false;

        rep(r, 0, n) {
            const auto &cols = rowsByChar[ch][r];
            if (sz(cols) < 2) continue;

            for (uint16_t c : cols) {
                rowBits[c >> 6] |= (1ULL << (c & 63));
            }

            for (uint16_t c : cols) {
                int w0 = c >> 6;
                rowBits[w0] &= ~(1ULL << (c & 63));
                uint64_t *dst = &seen[size_t(c) * words];
                rep(w, w0, words) {
                    if (dst[w] & rowBits[w]) {
                        found = true;
                        break;
                    }
                    dst[w] |= rowBits[w];
                }
                if (found) break;
            }

            if (found) {
                fill(rowBits.begin(), rowBits.end(), 0ULL);
                break;
            }
        }

        cout << (found ? "YES\n" : "NO\n");
    }

    return 0;
}

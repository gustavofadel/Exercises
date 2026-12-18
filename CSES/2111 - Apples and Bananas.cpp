#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define sz(x) (int)(x).size()
using ll = long long;
using cd = complex<double>;

void fft(vector<cd> &a, bool invert) {
    int n = sz(a);
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }

    for (int len = 2; len <= n; len <<= 1) {
        double ang = 2.0 * numbers::pi / len * (invert ? -1.0 : 1.0);
        int half = len >> 1;
        vector<cd> roots(half);
        rep(j, 0, half) roots[j] = cd(cos(ang * j), sin(ang * j));
        for (int i = 0; i < n; i += len) {
            rep(j, 0, half) {
                cd u = a[i + j];
                cd v = a[i + j + half] * roots[j];
                a[i + j] = u + v;
                a[i + j + half] = u - v;
            }
        }
    }

    if (invert) {
        for (cd &x : a) x /= n;
    }
}

int main() {
    fastio;
    int k, n, m;
    cin >> k >> n >> m;

    int len = 1;
    while (len <= 2 * k) len <<= 1;

    vector<cd> fa(len, 0), fb(len, 0);
    rep(i, 0, n) {
        int x;
        cin >> x;
        fa[x] += 1.0;
    }
    rep(i, 0, m) {
        int x;
        cin >> x;
        fb[x] += 1.0;
    }

    fft(fa, false);
    fft(fb, false);
    rep(i, 0, len) fa[i] *= fb[i];
    fft(fa, true);

    rep(w, 2, 2 * k + 1) {
        if (w > 2) cout << ' ';
        cout << llround(fa[w].real());
    }
    cout << '\n';
    return 0;
}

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
    int n, m;
    cin >> n >> m;

    int len = 1;
    while (len < n + m - 1) len <<= 1;

    vector<cd> fa(len, 0), fb(len, 0);
    rep(i, 0, n) {
        int x;
        cin >> x;
        fa[i] = x;
    }
    rep(i, 0, m) {
        int x;
        cin >> x;
        fb[m - 1 - i] = x;
    }

    fft(fa, false);
    fft(fb, false);
    rep(i, 0, len) fa[i] *= fb[i];
    fft(fa, true);

    rep(i, 0, n + m - 1) {
        if (i) cout << ' ';
        cout << llround(fa[i].real());
    }
    cout << '\n';
    return 0;
}

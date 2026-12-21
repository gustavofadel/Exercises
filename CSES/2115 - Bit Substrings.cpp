#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

struct cd {
    long double x, y;
    cd(long double x = 0, long double y = 0) : x(x), y(y) {}
    cd operator+(const cd &o) const { return {x + o.x, y + o.y}; }
    cd operator-(const cd &o) const { return {x - o.x, y - o.y}; }
    cd operator*(const cd &o) const { return {x * o.x - y * o.y, x * o.y + y * o.x}; }
};

void fft(vector<cd> &a, bool invert) {
    int n = sz(a);
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    const long double PI = acosl(-1.0L);
    for (int len = 2; len <= n; len <<= 1) {
        long double ang = 2.0L * PI / len * (invert ? -1 : 1);
        cd wlen(cosl(ang), sinl(ang));
        for (int i = 0; i < n; i += len) {
            cd w(1, 0);
            int half = len >> 1;
            rep(j, 0, half) {
                cd u = a[i + j];
                cd v = a[i + j + half] * w;
                a[i + j] = u + v;
                a[i + j + half] = u - v;
                w = w * wlen;
            }
        }
    }
    if (invert) {
        for (auto &z : a) {
            z.x /= n;
            z.y /= n;
        }
    }
}

int main() {
    fastio;
    string s;
    cin >> s;
    int n = sz(s);
    int ones = 0;
    for (char c : s) ones += (c == '1');
    vll cnt(ones + 1, 0);
    int pref = 0;
    cnt[0] = 1;
    for (char c : s) {
        if (c == '1') ++pref;
        ++cnt[pref];
    }
    ll ans0 = 0;
    rep(v, 0, ones + 1) {
        ans0 += cnt[v] * (cnt[v] - 1) / 2;
    }
    int m = ones;
    int fsz = 1;
    while (fsz < 2 * m + 1) fsz <<= 1;
    vector<cd> fa(fsz), fb(fsz);
    rep(v, 0, m + 1) {
        fa[v] = cd((long double)cnt[v], 0);
        fb[v] = cd((long double)cnt[m - v], 0);
    }
    fft(fa, false);
    fft(fb, false);
    rep(i, 0, fsz) fa[i] = fa[i] * fb[i];
    fft(fa, true);
    cout << ans0;
    rep(k, 1, n + 1) {
        ll val = 0;
        if (k <= m) val = llround(fa[m + k].x);
        cout << ' ' << val;
    }
    cout << '\n';
    return 0;
}

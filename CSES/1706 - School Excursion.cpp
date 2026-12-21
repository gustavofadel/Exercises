#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (b) - 1; i >= (a); --i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

struct DSU {
    vi p, s;
    DSU(int n) : p(n), s(n, 1) {
        iota(all(p), 0);
    }
    int find(int x) {
        while (p[x] != x) x = p[x] = p[p[x]];
        return x;
    }
    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;
        if (s[a] < s[b]) swap(a, b);
        p[b] = a;
        s[a] += s[b];
    }
};

int main() {
    fastio;
    int n, m;
    cin >> n >> m;
    DSU dsu(n);
    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        dsu.unite(a - 1, b - 1);
    }
    vi cnt(n + 1, 0);
    rep(i, 0, n) {
        if (dsu.find(i) == i) ++cnt[dsu.s[i]];
    }
    bitset<100001> dp;
    dp[0] = 1;
    rep(s, 1, n + 1) {
        int c = cnt[s];
        if (!c) continue;
        for (int b = 1; c > 0; b <<= 1) {
            int take = min(b, c);
            dp |= (dp << (take * s));
            c -= take;
        }
    }
    string out(n, '0');
    rep(i, 1, n + 1) {
        if (dp[i]) out[i - 1] = '1';
    }
    cout << out << '\n';
    return 0;
}

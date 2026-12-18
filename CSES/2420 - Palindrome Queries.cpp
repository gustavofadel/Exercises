#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;
using vll = vector<ll>;

struct ModBIT {
    int n;
    ll mod;
    vll tree;

    ModBIT(int n, ll mod) : n(n), mod(mod), tree(n + 2, 0) {}

    void add(int i, ll v) {
        for (; i <= n; i += i & -i) {
            tree[i] += v;
            if (tree[i] >= mod) tree[i] -= mod;
        }
    }

    ll sum(int i) const {
        ll s = 0;
        for (; i > 0; i -= i & -i) {
            s += tree[i];
            if (s >= mod) s -= mod;
        }
        return s;
    }

    ll range(int l, int r) const {
        ll res = sum(r) - sum(l - 1);
        if (res < 0) res += mod;
        return res;
    }
};

struct HashPair {
    int n;
    ll mod, base;
    vll pw;
    ModBIT fwd, rev;

    HashPair(int n, ll mod, ll base)
        : n(n), mod(mod), base(base), pw(n + 1, 1), fwd(n, mod), rev(n, mod) {
        rep(i, 1, n + 1) pw[i] = (pw[i - 1] * base) % mod;
    }

    void update(int pos, int oldCh, int newCh) {
        ll delta = (newCh - oldCh) % mod;
        if (delta < 0) delta += mod;
        fwd.add(pos, delta * pw[pos - 1] % mod);
        int rpos = n - pos + 1;
        rev.add(rpos, delta * pw[rpos - 1] % mod);
    }

    bool isPal(int a, int b) const {
        ll hf = fwd.range(a, b) * pw[n - b] % mod;
        ll hr = rev.range(n - b + 1, n - a + 1) * pw[a - 1] % mod;
        return hf == hr;
    }
};

int main() {
    fastio;
    int n, m;
    string s;
    cin >> n >> m >> s;

    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    ll base1 = uniform_int_distribution<ll>(137, 500000000)(rng);
    ll base2 = uniform_int_distribution<ll>(137, 500000000)(rng);

    HashPair h1(n, 1000000007LL, base1);
    HashPair h2(n, 1000000009LL, base2);

    rep(i, 0, n) {
        int v = s[i] - 'a' + 1;
        h1.update(i + 1, 0, v);
        h2.update(i + 1, 0, v);
    }

    while (m--) {
        int type;
        cin >> type;
        if (type == 1) {
            int k;
            char x;
            cin >> k >> x;
            int oldV = s[k - 1] - 'a' + 1;
            int newV = x - 'a' + 1;
            s[k - 1] = x;
            h1.update(k, oldV, newV);
            h2.update(k, oldV, newV);
        } else {
            int a, b;
            cin >> a >> b;
            bool ok = h1.isPal(a, b) && h2.isPal(a, b);
            cout << (ok ? "YES\n" : "NO\n");
        }
    }

    return 0;
}

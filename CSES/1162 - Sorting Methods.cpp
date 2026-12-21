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

struct BIT {
    int n;
    vi tree;

    BIT(int n) : n(n), tree(n + 1, 0) {}

    void add(int i, int v) {
        for (; i <= n; i += i & -i) tree[i] += v;
    }

    int sum(int i) const {
        int res = 0;
        for (; i > 0; i -= i & -i) res += tree[i];
        return res;
    }
};

int main() {
    fastio;
    int n;
    cin >> n;
    vi p(n + 1), pos(n + 1);
    rep(i, 1, n + 1) {
        cin >> p[i];
        pos[p[i]] = i;
    }

    BIT bit(n);
    ll ans1 = 0;
    rep(i, 1, n + 1) {
        ans1 += (i - 1) - bit.sum(p[i]);
        bit.add(p[i], 1);
    }

    vector<char> vis(n + 1, 0);
    int cycles = 0;
    rep(i, 1, n + 1) {
        if (!vis[i]) {
            ++cycles;
            int cur = i;
            while (!vis[cur]) {
                vis[cur] = 1;
                cur = p[cur];
            }
        }
    }
    int ans2 = n - cycles;

    vi tails;
    tails.reserve(n);
    rep(i, 1, n + 1) {
        auto it = lower_bound(all(tails), p[i]);
        if (it == tails.end()) tails.pb(p[i]);
        else *it = p[i];
    }
    int ans3 = n - sz(tails);

    int v = n;
    while (v > 1 && pos[v - 1] < pos[v]) --v;
    int ans4 = v - 1;

    cout << ans1 << ' ' << ans2 << ' ' << ans3 << ' ' << ans4 << '\n';
    return 0;
}

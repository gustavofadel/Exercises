#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;

int main() {
    fastio;
    int n;
    cin >> n;

    priority_queue<pair<int, int>> pq;
    ll sum = 0;
    rep(i, 1, n + 1) {
        int x;
        cin >> x;
        if (x < 0 || x >= n) {
            cout << "IMPOSSIBLE\n";
            return 0;
        }
        sum += x;
        if (x > 0) pq.push({x, i});
    }

    if (sum % 2 != 0) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }

    vector<pair<int, int>> edges;
    edges.reserve(sum / 2);
    vector<pair<int, int>> tmp;

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (sz(pq) < d) {
            cout << "IMPOSSIBLE\n";
            return 0;
        }
        tmp.clear();
        rep(i, 0, d) {
            auto [dv, v] = pq.top();
            pq.pop();
            edges.pb({u, v});
            if (dv - 1 > 0) tmp.pb({dv - 1, v});
        }
        for (auto &p : tmp) pq.push(p);
    }

    cout << sz(edges) << '\n';
    for (auto &[u, v] : edges) {
        cout << u << ' ' << v << '\n';
    }
    return 0;
}

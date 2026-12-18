#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;
using pil = pair<int, ll>;
using pli = pair<ll, int>;

int main() {
    fastio;
    int n, m, k;
    cin >> n >> m >> k;

    vector<vector<pil>> adj(n + 1);
    rep(i, 0, m) {
        int a, b;
        ll c;
        cin >> a >> b >> c;
        adj[a].pb({b, c});
    }

    priority_queue<pli, vector<pli>, greater<pli>> pq;
    vi cnt(n + 1, 0);
    vll ans;
    ans.reserve(k);

    pq.push({0, 1});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (cnt[u] >= k) continue;
        cnt[u]++;

        if (u == n) {
            ans.pb(d);
            if (cnt[n] == k) break;
        }

        for (auto &[v, w] : adj[u]) {
            if (cnt[v] < k) pq.push({d + w, v});
        }
    }

    rep(i, 0, k) cout << ans[i] << (i + 1 == k ? '\n' : ' ');
    return 0;
}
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

constexpr ll INF = 4e18;

int main() {
    fastio;
    int n;
    cin >> n;
    vll x(n);
    rep(i, 0, n) cin >> x[i];
    sort(all(x));

    vll val(n + 1, INF);
    vi L(n + 1, -1), R(n + 1, -1);
    vector<char> dead(n + 1, 0);

    R[0] = 1;
    L[n] = n - 1;
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    rep(i, 1, n) {
        val[i] = x[i] - x[i - 1];
        L[i] = i - 1;
        R[i] = i + 1;
        pq.push({val[i], i});
    }

    int max_k = n / 2;
    ll ans = 0;
    rep(k, 1, max_k + 1) {
        int u = -1;
        while (!pq.empty()) {
            auto [d, idx] = pq.top();
            pq.pop();
            if (!dead[idx] && d == val[idx]) {
                u = idx;
                break;
            }
        }
        ans += val[u];
        if (k > 1) cout << ' ';
        cout << ans;

        int l = L[u];
        int r = R[u];
        dead[l] = 1;
        dead[r] = 1;
        if (l == 0 || r == n || val[l] >= INF || val[r] >= INF) {
            val[u] = INF;
        } else {
            val[u] = val[l] + val[r] - val[u];
            pq.push({val[u], u});
        }
        L[u] = L[l];
        if (L[u] != -1) R[L[u]] = u;
        R[u] = R[r];
        if (R[u] != -1) L[R[u]] = u;
    }
    cout << '\n';
    return 0;
}

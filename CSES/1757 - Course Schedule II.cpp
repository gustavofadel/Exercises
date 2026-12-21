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

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vector<vi> revAdj(n + 1);
    vi outdeg(n + 1, 0);
    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        revAdj[b].pb(a);
        ++outdeg[a];
    }

    priority_queue<int> pq;
    rep(i, 1, n + 1) {
        if (outdeg[i] == 0) pq.push(i);
    }

    vi ans;
    ans.reserve(n);
    while (!pq.empty()) {
        int u = pq.top();
        pq.pop();
        ans.pb(u);
        for (int p : revAdj[u]) {
            if (--outdeg[p] == 0) pq.push(p);
        }
    }

    reverse(all(ans));
    rep(i, 0, n) {
        if (i > 0) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
    return 0;
}

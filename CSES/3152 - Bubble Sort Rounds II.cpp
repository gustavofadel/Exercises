#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (b) - 1; i >= (a); --i)
#define all(x) begin(x), end(x)
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

int main() {
    fastio;
    int n;
    ll k;
    cin >> n >> k;
    vi x(n);
    rep(i, 0, n) cin >> x[i];
    int w = (int)min<ll>(n - 1, k);
    priority_queue<int, vi, greater<int>> pq;
    rep(i, 0, w + 1) pq.push(x[i]);
    rep(i, 0, n) {
        if (i) cout << ' ';
        cout << pq.top();
        pq.pop();
        if (i + w + 1 < n) pq.push(x[i + w + 1]);
    }
    cout << '\n';
    return 0;
}

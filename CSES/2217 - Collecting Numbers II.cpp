#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
#define all(x) (x).begin(), (x).end()
using vi = vector<int>;

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vi a(n + 1), pos(n + 1);
    rep(i, 1, n + 1) {
        cin >> a[i];
        pos[a[i]] = i;
    }

    int rounds = 1;
    rep(i, 1, n) {
        if (pos[i] > pos[i + 1]) rounds++;
    }

    while (m--) {
        int l, r;
        cin >> l >> r;
        int u = a[l], v = a[r];

        vi affected;
        for (int x : {u - 1, u, v - 1, v}) {
            if (x >= 1 && x < n) affected.pb(x);
        }
        sort(all(affected));
        affected.erase(unique(all(affected)), affected.end());

        for (int x : affected) {
            if (pos[x] > pos[x + 1]) rounds--;
        }

        swap(a[l], a[r]);
        pos[u] = r;
        pos[v] = l;

        for (int x : affected) {
            if (pos[x] > pos[x + 1]) rounds++;
        }

        cout << rounds << '\n';
    }

    return 0;
}
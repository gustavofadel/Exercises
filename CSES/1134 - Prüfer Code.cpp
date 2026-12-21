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
    int n;
    cin >> n;

    vi code(n - 2);
    vi deg(n + 1, 1);
    rep(i, 0, n - 2) {
        cin >> code[i];
        ++deg[code[i]];
    }

    int ptr = 1;
    while (ptr <= n && deg[ptr] != 1) ++ptr;
    int leaf = ptr;

    rep(i, 0, n - 2) {
        int x = code[i];
        cout << leaf << ' ' << x << '\n';
        --deg[leaf];
        --deg[x];
        if (deg[x] == 1 && x < ptr) {
            leaf = x;
        } else {
            ++ptr;
            while (ptr <= n && deg[ptr] != 1) ++ptr;
            leaf = ptr;
        }
    }

    int u = -1, v = -1;
    rep(i, 1, n + 1) {
        if (deg[i] == 1) {
            if (u == -1) u = i;
            else v = i;
        }
    }
    cout << u << ' ' << v << '\n';
    return 0;
}

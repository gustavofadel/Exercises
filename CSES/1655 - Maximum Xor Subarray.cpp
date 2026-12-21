#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)

const int MAXNODES = 6000050;
int tr[MAXNODES][2];
int nodes = 1;

void insertVal(int x) {
    int cur = 0;
    per(b, 29, 0) {
        int bit = (x >> b) & 1;
        if (!tr[cur][bit]) tr[cur][bit] = nodes++;
        cur = tr[cur][bit];
    }
}

int queryMax(int x) {
    int cur = 0;
    int res = 0;
    per(b, 29, 0) {
        int bit = (x >> b) & 1;
        if (tr[cur][bit ^ 1]) {
            res |= (1 << b);
            cur = tr[cur][bit ^ 1];
        } else {
            cur = tr[cur][bit];
        }
    }
    return res;
}

int main() {
    fastio;
    int n;
    cin >> n;
    insertVal(0);
    int pref = 0;
    int ans = 0;
    rep(i, 0, n) {
        int x;
        cin >> x;
        pref ^= x;
        ans = max(ans, queryMax(pref));
        insertVal(pref);
    }
    cout << ans << '\n';
    return 0;
}

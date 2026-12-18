#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)

const int LIMIT = 2000;

int g[LIMIT];
int seen[LIMIT];

int main() {
    fastio;
    rep(i, 3, LIMIT) {
        for (int j = 1; 2 * j < i; ++j) {
            int xr = g[j] ^ g[i - j];
            if (xr < LIMIT) seen[xr] = i;
        }
        int mex = 0;
        while (seen[mex] == i) mex++;
        g[i] = mex;
    }

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        cout << (n >= LIMIT || g[n] > 0 ? "first\n" : "second\n");
    }
    return 0;
}
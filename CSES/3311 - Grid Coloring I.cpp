#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vector<string> grid(n);
    rep(i, 0, n) cin >> grid[i];

    rep(i, 0, n) {
        rep(j, 0, m) {
            if ((i + j) % 2 == 0) {
                grid[i][j] = (grid[i][j] == 'A' ? 'B' : 'A');
            } else {
                grid[i][j] = (grid[i][j] == 'C' ? 'D' : 'C');
            }
        }
        cout << grid[i] << '\n';
    }

    return 0;
}
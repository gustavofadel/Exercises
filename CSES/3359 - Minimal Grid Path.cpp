#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
using pii = pair<int, int>;

bool vis[3000][3000];

int main() {
    fastio;
    int n;
    cin >> n;

    vector<string> grid(n);
    rep(i, 0, n) cin >> grid[i];

    string ans;
    ans.reserve(2 * n - 1);
    ans.pb(grid[0][0]);

    vector<pii> cur, nxt;
    cur.reserve(n);
    nxt.reserve(n);
    cur.pb({0, 0});

    rep(step, 0, 2 * n - 2) {
        char bestChar = 'Z' + 1;
        for (auto &[r, c] : cur) {
            if (r + 1 < n) bestChar = min(bestChar, grid[r + 1][c]);
            if (c + 1 < n) bestChar = min(bestChar, grid[r][c + 1]);
        }

        ans.pb(bestChar);
        nxt.clear();

        for (auto &[r, c] : cur) {
            if (r + 1 < n && grid[r + 1][c] == bestChar && !vis[r + 1][c]) {
                vis[r + 1][c] = true;
                nxt.pb({r + 1, c});
            }
            if (c + 1 < n && grid[r][c + 1] == bestChar && !vis[r][c + 1]) {
                vis[r][c + 1] = true;
                nxt.pb({r, c + 1});
            }
        }

        cur.swap(nxt);
    }

    cout << ans << '\n';
    return 0;
}
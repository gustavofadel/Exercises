#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)

const int dr[4] = {-1, 1, 0, 0};
const int dc[4] = {0, 0, -1, 1};

int pathDir[48];
bool vis[9][9];

int solve(int idx, int r, int c) {
    if ((vis[r][c - 1] && vis[r][c + 1]) && (!vis[r - 1][c] && !vis[r + 1][c])) return 0;
    if ((vis[r - 1][c] && vis[r + 1][c]) && (!vis[r][c - 1] && !vis[r][c + 1])) return 0;
    if (r == 7 && c == 1) return idx == 48 ? 1 : 0;
    if (idx == 48) return 0;

    vis[r][c] = true;
    int res = 0;

    if (pathDir[idx] < 4) {
        int nr = r + dr[pathDir[idx]];
        int nc = c + dc[pathDir[idx]];
        if (!vis[nr][nc]) res += solve(idx + 1, nr, nc);
    } else {
        rep(d, 0, 4) {
            int nr = r + dr[d];
            int nc = c + dc[d];
            if (!vis[nr][nc]) res += solve(idx + 1, nr, nc);
        }
    }

    vis[r][c] = false;
    return res;
}

int main() {
    fastio;
    string s;
    cin >> s;

    rep(i, 0, 48) {
        if (s[i] == 'U') pathDir[i] = 0;
        else if (s[i] == 'D') pathDir[i] = 1;
        else if (s[i] == 'L') pathDir[i] = 2;
        else if (s[i] == 'R') pathDir[i] = 3;
        else pathDir[i] = 4;
    }

    rep(i, 0, 9) {
        vis[0][i] = vis[8][i] = vis[i][0] = vis[i][8] = true;
    }

    cout << solve(0, 1, 1) << '\n';
    return 0;
}
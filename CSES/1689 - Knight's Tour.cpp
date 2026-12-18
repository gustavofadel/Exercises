#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define pb push_back

const int dr[8] = {-2, -2, -1, -1, 1, 1, 2, 2};
const int dc[8] = {-1, 1, -2, 2, -2, 2, -1, 1};

int board[8][8];

bool inside(int r, int c) {
    return r >= 0 && r < 8 && c >= 0 && c < 8;
}

int countMoves(int r, int c) {
    int cnt = 0;
    rep(d, 0, 8) {
        int nr = r + dr[d], nc = c + dc[d];
        if (inside(nr, nc) && board[nr][nc] == 0) cnt++;
    }
    return cnt;
}

bool solve(int r, int c, int step) {
    board[r][c] = step;
    if (step == 64) return true;

    vector<tuple<int, int, int>> moves;
    rep(d, 0, 8) {
        int nr = r + dr[d], nc = c + dc[d];
        if (inside(nr, nc) && board[nr][nc] == 0) {
            moves.pb({countMoves(nr, nc), nr, nc});
        }
    }
    sort(all(moves));

    for (auto &[deg, nr, nc] : moves) {
        if (solve(nr, nc, step + 1)) return true;
    }

    board[r][c] = 0;
    return false;
}

int main() {
    fastio;
    int x, y;
    cin >> x >> y;

    solve(y - 1, x - 1, 1);

    rep(i, 0, 8) {
        rep(j, 0, 8) {
            cout << board[i][j] << (j == 7 ? '\n' : ' ');
        }
    }

    return 0;
}
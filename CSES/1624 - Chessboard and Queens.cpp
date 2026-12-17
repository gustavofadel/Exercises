#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)

string board[8];
bool colUsed[8], diag1[15], diag2[15];
int ways = 0;

void backtrack(int r) {
    if (r == 8) {
        ways++;
        return;
    }

    rep(c, 0, 8) {
        if (board[r][c] == '*' || colUsed[c] || diag1[r + c] || diag2[r - c + 7]) continue;
        colUsed[c] = diag1[r + c] = diag2[r - c + 7] = true;
        backtrack(r + 1);
        colUsed[c] = diag1[r + c] = diag2[r - c + 7] = false;
    }
}

int main() {
    fastio;
    rep(i, 0, 8) cin >> board[i];
    backtrack(0);
    cout << ways << '\n';
    return 0;
}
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
    int n, k;
    cin >> n >> k;

    vector<string> grid(n);
    rep(i, 0, n) {
        cin >> grid[i];
    }

    vector<vi> upRun(n, vi(n, 1));
    vll ans(k, 0);

    rep(i, 0, n) {
        int run = 0;
        rep(j, 0, n) {
            if (i > 0 && grid[i][j] == grid[i - 1][j]) {
                upRun[i][j] = upRun[i - 1][j] + 1;
            }
            if (j > 0 && grid[i][j] == grid[i][j - 1]) {
                run++;
            } else {
                run = 1;
            }
            ans[grid[i][j] - 'A'] += run;
        }
    }

    rep(r1, 0, n) {
        const string &topRow = grid[r1];
        rep(r2, r1 + 1, n) {
            const string &botRow = grid[r2];
            const vi &up = upRun[r2];
            int h = r2 - r1 + 1;
            int curChar = -1;
            int goodCols = 0;
            rep(c, 0, n) {
                if (topRow[c] != botRow[c]) {
                    curChar = -1;
                    goodCols = 0;
                } else {
                    int ch = topRow[c] - 'A';
                    if (ch != curChar) {
                        curChar = ch;
                        goodCols = 0;
                    }
                    if (up[c] >= h) {
                        goodCols++;
                        ans[ch] += goodCols;
                    }
                }
            }
        }
    }

    rep(c, 0, k) {
        cout << ans[c] << '\n';
    }
    return 0;
}

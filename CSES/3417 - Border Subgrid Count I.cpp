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

static uint16_t tlRun[3000][3000];
static uint16_t brRun[3000][3000];
static int bitArr[3005];
static int headArr[3005];
static int nextArr[3005];

static inline void bitAdd(int idx, int val, int limit) {
    for (; idx <= limit; idx += idx & -idx) {
        bitArr[idx] += val;
    }
}

static inline int bitSum(int idx) {
    int s = 0;
    for (; idx > 0; idx -= idx & -idx) {
        s += bitArr[idx];
    }
    return s;
}

int main() {
    fastio;
    int n, k;
    cin >> n >> k;

    vector<string> grid(n);
    rep(i, 0, n) {
        cin >> grid[i];
    }

    vi downRun(n, 0);
    per(i, n - 1, 0) {
        int rightRun = 0;
        per(j, n - 1, 0) {
            if (j + 1 < n && grid[i][j] == grid[i][j + 1]) {
                rightRun++;
            } else {
                rightRun = 1;
            }
            if (i + 1 < n && grid[i][j] == grid[i + 1][j]) {
                downRun[j]++;
            } else {
                downRun[j] = 1;
            }
            tlRun[i][j] = (uint16_t)min(rightRun, downRun[j]);
        }
    }

    vi upRun(n, 0);
    rep(i, 0, n) {
        int leftRun = 0;
        rep(j, 0, n) {
            if (j > 0 && grid[i][j] == grid[i][j - 1]) {
                leftRun++;
            } else {
                leftRun = 1;
            }
            if (i > 0 && grid[i][j] == grid[i - 1][j]) {
                upRun[j]++;
            } else {
                upRun[j] = 1;
            }
            brRun[i][j] = (uint16_t)min(leftRun, upRun[j]);
        }
    }

    vll ans(k, 0);
    rep(diag, -(n - 1), n) {
        int r0 = diag >= 0 ? diag : 0;
        int c0 = diag >= 0 ? 0 : -diag;
        int len = n - max(r0, c0);

        rep(i, 0, len + 1) {
            bitArr[i] = 0;
            headArr[i] = -1;
        }

        int curActive = 0;
        rep(p, 0, len) {
            for (int u = headArr[p]; u != -1; u = nextArr[u]) {
                bitAdd(u + 1, -1, len);
                curActive--;
            }

            int r = r0 + p;
            int c = c0 + p;
            int ch = grid[r][c] - 'A';
            int br = brRun[r][c];
            int tl = tlRun[r][c];

            ans[ch]++;
            if (br > 1 && curActive > 0) {
                int lim = p - br + 1;
                int before = lim > 0 ? bitSum(lim) : 0;
                ans[ch] += curActive - before;
            }

            if (tl > 1 && p + 1 < len) {
                bitAdd(p + 1, 1, len);
                curActive++;
                int expPos = p + tl;
                if (expPos < len) {
                    nextArr[p] = headArr[expPos];
                    headArr[expPos] = p;
                }
            }
        }
    }

    rep(c, 0, k) {
        cout << ans[c] << '\n';
    }
    return 0;
}

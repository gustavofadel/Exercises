#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
using vi = vector<int>;

static const int PAT59[5][9] = {
    {0, 0, 1, 1, 2, 2, 3, 3, 4},
    {0, 5, 1, 6, 2, 7, 3, 4, 4},
    {5, 5, 8, 6, 6, 7, 7, 9, 9},
    {10, 8, 8, 11, 12, 12, 13, 9, 14},
    {10, 10, 11, 11, 12, 13, 13, 14, 14}
};

struct Tiler {
    int n, m, curId;
    vector<vi> grid;

    Tiler(int n, int m) : n(n), m(m), curId(0), grid(n, vi(m, -1)) {}

    void fill2x3(int r, int c) {
        int a = curId++, b = curId++;
        grid[r][c] = a;
        grid[r][c + 1] = a;
        grid[r + 1][c] = a;
        grid[r][c + 2] = b;
        grid[r + 1][c + 1] = b;
        grid[r + 1][c + 2] = b;
    }

    void fill3x2(int r, int c) {
        int a = curId++, b = curId++;
        grid[r][c] = a;
        grid[r][c + 1] = a;
        grid[r + 1][c] = a;
        grid[r + 1][c + 1] = b;
        grid[r + 2][c] = b;
        grid[r + 2][c + 1] = b;
    }

    void fill5x9(int r, int c) {
        int base = curId;
        curId += 15;
        rep(i, 0, 5) rep(j, 0, 9) grid[r + i][c + j] = base + PAT59[i][j];
    }

    void fill9x5(int r, int c) {
        int base = curId;
        curId += 15;
        rep(i, 0, 5) rep(j, 0, 9) grid[r + j][c + i] = base + PAT59[i][j];
    }

    void fillRect(int r, int c, int R, int C) {
        if (R == 0 || C == 0) return;
        if (R % 2 == 0 && C % 3 == 0) {
            for (int i = 0; i < R; i += 2)
                for (int j = 0; j < C; j += 3)
                    fill2x3(r + i, c + j);
        } else if (R % 3 == 0 && C % 2 == 0) {
            for (int i = 0; i < R; i += 3)
                for (int j = 0; j < C; j += 2)
                    fill3x2(r + i, c + j);
        } else if (R % 2 == 1 && C % 2 == 0 && C % 3 == 0) {
            fillRect(r, c, 3, C);
            fillRect(r + 3, c, R - 3, C);
        } else if (R % 2 == 0 && C % 2 == 1 && R % 3 == 0) {
            fillRect(r, c, R, 3);
            fillRect(r, c + 3, R, C - 3);
        } else if (C % 3 == 0) {
            fill5x9(r, c);
            if (C > 9) fillRect(r, c + 9, 5, C - 9);
            if (R > 5) fillRect(r + 5, c, R - 5, C);
        } else {
            fill9x5(r, c);
            if (R > 9) fillRect(r + 9, c, R - 9, 5);
            if (C > 5) fillRect(r, c + 5, R, C - 5);
        }
    }
};

int main() {
    fastio;
    int t;
    cin >> t;
    while (t--) {
        int n, m;
        cin >> n >> m;
        bool swapped = false;
        int R = n, C = m;
        if (R > C) {
            swap(R, C);
            swapped = true;
        }
        if ((R * C) % 3 != 0 || R < 2 || (R == 3 && C % 2 == 1)) {
            cout << "NO\n";
            continue;
        }

        Tiler tiler(R, C);
        tiler.fillRect(0, 0, R, C);
        int total = tiler.curId;
        vector<vi> adj(total);
        const int dr[4] = {-1, 1, 0, 0};
        const int dc[4] = {0, 0, -1, 1};
        rep(i, 0, R) {
            rep(j, 0, C) {
                int u = tiler.grid[i][j];
                rep(d, 0, 4) {
                    int ni = i + dr[d], nj = j + dc[d];
                    if (ni >= 0 && ni < R && nj >= 0 && nj < C) {
                        int v = tiler.grid[ni][nj];
                        if (u != v) adj[u].pb(v);
                    }
                }
            }
        }

        vi col(total, -1);
        vi used(26, -1);
        rep(u, 0, total) {
            for (int v : adj[u]) {
                if (col[v] != -1) used[col[v]] = u;
            }
            int c = 0;
            while (used[c] == u) ++c;
            col[u] = c;
        }

        cout << "YES\n";
        if (!swapped) {
            rep(i, 0, n) {
                string line(m, 'A');
                rep(j, 0, m) line[j] = char('A' + col[tiler.grid[i][j]]);
                cout << line << '\n';
            }
        } else {
            rep(i, 0, n) {
                string line(m, 'A');
                rep(j, 0, m) line[j] = char('A' + col[tiler.grid[j][i]]);
                cout << line << '\n';
            }
        }
    }
    return 0;
}

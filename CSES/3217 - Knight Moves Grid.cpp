#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using vi = vector<int>;
using pii = pair<int, int>;

const int dr[8] = {-2, -2, -1, -1, 1, 1, 2, 2};
const int dc[8] = {-1, 1, -2, 2, -2, 2, -1, 1};

int main() {
    fastio;
    int n;
    cin >> n;

    vector<vi> dist(n, vi(n, -1));
    queue<pii> q;
    dist[0][0] = 0;
    q.push({0, 0});

    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();

        rep(d, 0, 8) {
            int nr = r + dr[d];
            int nc = c + dc[d];
            if (nr >= 0 && nr < n && nc >= 0 && nc < n && dist[nr][nc] == -1) {
                dist[nr][nc] = dist[r][c] + 1;
                q.push({nr, nc});
            }
        }
    }

    rep(i, 0, n) {
        rep(j, 0, n) {
            cout << dist[i][j] << (j + 1 == n ? '\n' : ' ');
        }
    }

    return 0;
}
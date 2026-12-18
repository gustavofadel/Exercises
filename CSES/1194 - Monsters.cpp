#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using vi = vector<int>;
using pii = pair<int, int>;

const int INF = 1e9;
const int dr[4] = {1, -1, 0, 0};
const int dc[4] = {0, 0, -1, 1};
const char dirChar[4] = {'D', 'U', 'L', 'R'};

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vector<string> grid(n);
    vector<vi> monsterDist(n, vi(m, INF));
    queue<pii> mq;
    pii start;

    rep(i, 0, n) {
        cin >> grid[i];
        rep(j, 0, m) {
            if (grid[i][j] == 'M') {
                monsterDist[i][j] = 0;
                mq.push({i, j});
            } else if (grid[i][j] == 'A') {
                start = {i, j};
            }
        }
    }

    while (!mq.empty()) {
        auto [r, c] = mq.front();
        mq.pop();
        rep(d, 0, 4) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < n && nc >= 0 && nc < m && grid[nr][nc] != '#' && monsterDist[nr][nc] == INF) {
                monsterDist[nr][nc] = monsterDist[r][c] + 1;
                mq.push({nr, nc});
            }
        }
    }

    vector<vi> dist(n, vi(m, -1)), parentDir(n, vi(m, -1));
    queue<pii> q;
    dist[start.first][start.second] = 0;
    q.push(start);

    pii exitCell = {-1, -1};

    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();

        if (r == 0 || r == n - 1 || c == 0 || c == m - 1) {
            exitCell = {r, c};
            break;
        }

        rep(d, 0, 4) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < n && nc >= 0 && nc < m && grid[nr][nc] != '#' && dist[nr][nc] == -1) {
                if (dist[r][c] + 1 < monsterDist[nr][nc]) {
                    dist[nr][nc] = dist[r][c] + 1;
                    parentDir[nr][nc] = d;
                    q.push({nr, nc});
                }
            }
        }
    }

    if (exitCell.first == -1) {
        cout << "NO\n";
        return 0;
    }

    string path;
    int r = exitCell.first, c = exitCell.second;
    while (r != start.first || c != start.second) {
        int d = parentDir[r][c];
        path.pb(dirChar[d]);
        r -= dr[d];
        c -= dc[d];
    }
    reverse(all(path));

    cout << "YES\n" << sz(path) << '\n' << path << '\n';
    return 0;
}
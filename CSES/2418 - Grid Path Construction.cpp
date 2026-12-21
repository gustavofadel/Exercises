#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using vi = vector<int>;
using pii = pair<int, int>;

bool isPossible(int n, int m, int y1, int x1, int y2, int x2) {
    if (y1 == y2 && x1 == x2) return false;
    if (n > m) return isPossible(m, n, x1, y1, x2, y2);
    int c1 = (y1 + x1) & 1;
    int c2 = (y2 + x2) & 1;
    if ((n * m) % 2 == 0) {
        if (c1 == c2) return false;
    } else {
        if (c1 != 0 || c2 != 0) return false;
    }
    if (n == 1) return (x1 == 1 && x2 == m) || (x1 == m && x2 == 1);
    if (n == 2) return !(x1 == x2 && 1 < x1 && x1 < m);
    if (n == 3 && m % 2 == 0) {
        int xs = (c1 == 1) ? x1 : x2;
        int xt = (c1 == 1) ? x2 : x1;
        if ((xs | 1) < xt) return false;
    }
    return true;
}

vector<pii> solveDFS(int n, int m, int y1, int x1, int y2, int x2) {
    int total = n * m;
    vector<vi> vis(n + 1, vi(m + 1, 0));
    vector<pii> path;
    path.reserve(total);
    const int dy[4] = {-1, 1, 0, 0};
    const int dx[4] = {0, 0, -1, 1};

    auto dfs = [&](auto &self, int y, int x, int cnt) -> bool {
        vis[y][x] = 1;
        path.pb({y, x});
        if (cnt == total) return y == y2 && x == x2;
        if (y == y2 && x == x2) {
            vis[y][x] = 0;
            path.pop_back();
            return false;
        }
        rep(d, 0, 4) {
            int ny = y + dy[d], nx = x + dx[d];
            if (ny >= 1 && ny <= n && nx >= 1 && nx <= m && !vis[ny][nx]) {
                if (self(self, ny, nx, cnt + 1)) return true;
            }
        }
        vis[y][x] = 0;
        path.pop_back();
        return false;
    };

    dfs(dfs, y1, x1, 1);
    return path;
}

vector<pii> solvePath(int n, int m, int y1, int x1, int y2, int x2) {
    if (n > m) {
        auto p = solvePath(m, n, x1, y1, x2, y2);
        for (auto &pt : p) swap(pt.first, pt.second);
        return p;
    }

    if (n == 1) {
        vector<pii> p;
        if (x1 < x2) {
            rep(x, x1, x2 + 1) p.pb({1, x});
        } else {
            per(x, x1, x2) p.pb({1, x});
        }
        return p;
    }

    if (n == 2) {
        if (x1 > x2) {
            auto p = solvePath(2, m, y2, x2, y1, x1);
            reverse(all(p));
            return p;
        }
        vector<pii> p;
        p.reserve(2 * m);
        if (x1 == x2) {
            if (x1 == 1) {
                rep(x, 1, m + 1) p.pb({y1, x});
                per(x, m, 1) p.pb({3 - y1, x});
            } else {
                per(x, m, 1) p.pb({y1, x});
                rep(x, 1, m + 1) p.pb({3 - y1, x});
            }
            return p;
        }
        per(x, x1, 1) p.pb({y1, x});
        rep(x, 1, x1 + 1) p.pb({3 - y1, x});
        int r = 3 - y1;
        int c = x1 + 1;
        p.pb({r, c});
        while (c < x2) {
            r = 3 - r;
            p.pb({r, c});
            ++c;
            p.pb({r, c});
        }
        rep(x, x2 + 1, m + 1) p.pb({r, x});
        per(x, m, x2) p.pb({3 - r, x});
        return p;
    }

    if (m >= 4 && min(x1, x2) > 2 && isPossible(n, m - 2, y1, x1 - 2, y2, x2 - 2)) {
        auto p = solvePath(n, m - 2, y1, x1 - 2, y2, x2 - 2);
        for (auto &pt : p) pt.second += 2;
        int idx = -1;
        rep(i, 0, sz(p) - 1) {
            if (p[i].second == 3 && p[i + 1].second == 3) {
                idx = i;
                break;
            }
        }
        vector<pii> res;
        res.reserve(n * m);
        rep(i, 0, idx + 1) res.pb(p[i]);
        int r1 = p[idx].first, r2 = p[idx + 1].first;
        if (r1 < r2) {
            per(r, r1, 1) res.pb({r, 2});
            rep(r, 1, n + 1) res.pb({r, 1});
            per(r, n, r2) res.pb({r, 2});
        } else {
            rep(r, r1, n + 1) res.pb({r, 2});
            per(r, n, 1) res.pb({r, 1});
            rep(r, 1, r2 + 1) res.pb({r, 2});
        }
        rep(i, idx + 1, sz(p)) res.pb(p[i]);
        return res;
    }

    if (m >= 4 && max(x1, x2) <= m - 2 && isPossible(n, m - 2, y1, x1, y2, x2)) {
        auto p = solvePath(n, m - 2, y1, x1, y2, x2);
        int idx = -1;
        rep(i, 0, sz(p) - 1) {
            if (p[i].second == m - 2 && p[i + 1].second == m - 2) {
                idx = i;
                break;
            }
        }
        vector<pii> res;
        res.reserve(n * m);
        rep(i, 0, idx + 1) res.pb(p[i]);
        int r1 = p[idx].first, r2 = p[idx + 1].first;
        if (r1 < r2) {
            per(r, r1, 1) res.pb({r, m - 1});
            rep(r, 1, n + 1) res.pb({r, m});
            per(r, n, r2) res.pb({r, m - 1});
        } else {
            rep(r, r1, n + 1) res.pb({r, m - 1});
            per(r, n, 1) res.pb({r, m});
            rep(r, 1, r2 + 1) res.pb({r, m - 1});
        }
        rep(i, idx + 1, sz(p)) res.pb(p[i]);
        return res;
    }

    if (n >= 4 && min(y1, y2) > 2 && isPossible(n - 2, m, y1 - 2, x1, y2 - 2, x2)) {
        auto p = solvePath(n - 2, m, y1 - 2, x1, y2 - 2, x2);
        for (auto &pt : p) pt.first += 2;
        int idx = -1;
        rep(i, 0, sz(p) - 1) {
            if (p[i].first == 3 && p[i + 1].first == 3) {
                idx = i;
                break;
            }
        }
        vector<pii> res;
        res.reserve(n * m);
        rep(i, 0, idx + 1) res.pb(p[i]);
        int c1 = p[idx].second, c2 = p[idx + 1].second;
        if (c1 < c2) {
            per(c, c1, 1) res.pb({2, c});
            rep(c, 1, m + 1) res.pb({1, c});
            per(c, m, c2) res.pb({2, c});
        } else {
            rep(c, c1, m + 1) res.pb({2, c});
            per(c, m, 1) res.pb({1, c});
            rep(c, 1, c2 + 1) res.pb({2, c});
        }
        rep(i, idx + 1, sz(p)) res.pb(p[i]);
        return res;
    }

    if (n >= 4 && max(y1, y2) <= n - 2 && isPossible(n - 2, m, y1, x1, y2, x2)) {
        auto p = solvePath(n - 2, m, y1, x1, y2, x2);
        int idx = -1;
        rep(i, 0, sz(p) - 1) {
            if (p[i].first == n - 2 && p[i + 1].first == n - 2) {
                idx = i;
                break;
            }
        }
        vector<pii> res;
        res.reserve(n * m);
        rep(i, 0, idx + 1) res.pb(p[i]);
        int c1 = p[idx].second, c2 = p[idx + 1].second;
        if (c1 < c2) {
            per(c, c1, 1) res.pb({n - 1, c});
            rep(c, 1, m + 1) res.pb({n, c});
            per(c, m, c2) res.pb({n - 1, c});
        } else {
            rep(c, c1, m + 1) res.pb({n - 1, c});
            per(c, m, 1) res.pb({n, c});
            rep(c, 1, c2 + 1) res.pb({n - 1, c});
        }
        rep(i, idx + 1, sz(p)) res.pb(p[i]);
        return res;
    }

    if (x1 != x2) {
        bool sw = (x1 > x2);
        int ly = sw ? y2 : y1, lx = sw ? x2 : x1;
        int ry = sw ? y1 : y2, rx = sw ? x1 : x2;
        rep(k, lx, rx) {
            rep(r, 1, n + 1) {
                if (isPossible(n, k, ly, lx, r, k) && isPossible(n, m - k, r, 1, ry, rx - k)) {
                    auto p1 = solvePath(n, k, ly, lx, r, k);
                    auto p2 = solvePath(n, m - k, r, 1, ry, rx - k);
                    for (auto &pt : p2) pt.second += k;
                    p1.insert(p1.end(), all(p2));
                    if (sw) reverse(all(p1));
                    return p1;
                }
            }
        }
    }

    if (y1 != y2) {
        bool sw = (y1 > y2);
        int ty = sw ? y2 : y1, tx = sw ? x2 : x1;
        int by = sw ? y1 : y2, bx = sw ? x1 : x2;
        rep(k, ty, by) {
            rep(c, 1, m + 1) {
                if (isPossible(k, m, ty, tx, k, c) && isPossible(n - k, m, 1, c, by - k, bx)) {
                    auto p1 = solvePath(k, m, ty, tx, k, c);
                    auto p2 = solvePath(n - k, m, 1, c, by - k, bx);
                    for (auto &pt : p2) pt.first += k;
                    p1.insert(p1.end(), all(p2));
                    if (sw) reverse(all(p1));
                    return p1;
                }
            }
        }
    }

    return solveDFS(n, m, y1, x1, y2, x2);
}

int main() {
    fastio;
    int t;
    cin >> t;
    while (t--) {
        int n, m, y1, x1, y2, x2;
        cin >> n >> m >> y1 >> x1 >> y2 >> x2;
        if (!isPossible(n, m, y1, x1, y2, x2)) {
            cout << "NO\n";
            continue;
        }
        auto p = solvePath(n, m, y1, x1, y2, x2);
        string ans;
        ans.reserve(n * m - 1);
        rep(i, 0, sz(p) - 1) {
            int dy = p[i + 1].first - p[i].first;
            int dx = p[i + 1].second - p[i].second;
            if (dy == -1) ans.pb('U');
            else if (dy == 1) ans.pb('D');
            else if (dx == -1) ans.pb('L');
            else ans.pb('R');
        }
        cout << "YES\n" << ans << '\n';
    }
    return 0;
}

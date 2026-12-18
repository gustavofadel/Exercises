#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using vi = vector<int>;

constexpr int INF = 1000000000;

int main() {
    fastio;
    int n;
    cin >> n;

    vector<vi> cost(n + 1, vi(n + 1, 0));
    rep(i, 1, n + 1) {
        rep(j, 1, n + 1) cin >> cost[i][j];
    }

    vi u(n + 1, 0), v(n + 1, 0), p(n + 1, 0), way(n + 1, 0);
    rep(i, 1, n + 1) {
        p[0] = i;
        int j0 = 0;
        vi minv(n + 1, INF);
        vector<uint8_t> used(n + 1, 0);
        do {
            used[j0] = 1;
            int i0 = p[j0], delta = INF, j1 = 0;
            rep(j, 1, n + 1) {
                if (used[j]) continue;
                int cur = cost[i0][j] - u[i0] - v[j];
                if (cur < minv[j]) {
                    minv[j] = cur;
                    way[j] = j0;
                }
                if (minv[j] < delta) {
                    delta = minv[j];
                    j1 = j;
                }
            }
            rep(j, 0, n + 1) {
                if (used[j]) {
                    u[p[j]] += delta;
                    v[j] -= delta;
                } else {
                    minv[j] -= delta;
                }
            }
            j0 = j1;
        } while (p[j0] != 0);

        do {
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0);
    }

    vi taskOf(n + 1, 0);
    rep(j, 1, n + 1) taskOf[p[j]] = j;

    cout << -v[0] << '\n';
    rep(i, 1, n + 1) {
        cout << i << ' ' << taskOf[i] << '\n';
    }
    return 0;
}

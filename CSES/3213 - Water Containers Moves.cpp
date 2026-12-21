#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (b) - 1; i >= (a); --i)
#define all(x) begin(x), end(x)
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

int main() {
    fastio;
    int a, b, x;
    cin >> a >> b >> x;
    if (x > a) {
        cout << -1 << '\n';
        return 0;
    }

    int num_states = 2 * a + 2 * b;
    auto get_id = [&](int u, int v) -> int {
        if (v == 0) return u;
        if (v == b) return (a + 1) + u;
        if (u == 0) return 2 * (a + 1) + (v - 1);
        return 2 * (a + 1) + (b - 1) + (v - 1);
    };

    vector<pair<int, int>> state_uv(num_states);
    rep(u, 0, a + 1) state_uv[get_id(u, 0)] = {u, 0};
    rep(u, 0, a + 1) state_uv[get_id(u, b)] = {u, b};
    rep(v, 1, b) state_uv[get_id(0, v)] = {0, v};
    rep(v, 1, b) state_uv[get_id(a, v)] = {a, v};

    const ll INF = (1LL << 60);
    vll dist(num_states, INF);
    vi par_state(num_states, -1);
    vi par_move(num_states, -1);

    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    int start = get_id(0, 0);
    dist[start] = 0;
    pq.push({0, start});

    int goal = -1;
    while (!pq.empty()) {
        auto [d, id] = pq.top();
        pq.pop();
        if (d != dist[id]) continue;
        auto [u, v] = state_uv[id];
        if (u == x) {
            goal = id;
            break;
        }

        auto relax = [&](int nu, int nv, int w, int mv) {
            if (w <= 0) return;
            int nid = get_id(nu, nv);
            if (d + w < dist[nid]) {
                dist[nid] = d + w;
                par_state[nid] = id;
                par_move[nid] = mv;
                pq.push({dist[nid], nid});
            }
        };

        relax(a, v, a - u, 0);
        relax(u, b, b - v, 1);
        relax(0, v, u, 2);
        relax(u, 0, v, 3);
        int ab = min(u, b - v);
        relax(u - ab, v + ab, ab, 4);
        int ba = min(v, a - u);
        relax(u + ba, v - ba, ba, 5);
    }

    if (goal == -1) {
        cout << -1 << '\n';
        return 0;
    }

    static const string names[6] = {
        "FILL A", "FILL B", "EMPTY A", "EMPTY B", "MOVE A B", "MOVE B A"
    };
    vi moves;
    for (int cur = goal; cur != start; cur = par_state[cur]) {
        moves.pb(par_move[cur]);
    }
    reverse(all(moves));
    cout << sz(moves) << ' ' << dist[goal] << '\n';
    for (int mv : moves) cout << names[mv] << '\n';
    return 0;
}

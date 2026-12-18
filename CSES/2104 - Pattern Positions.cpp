#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define pb push_back
#define sz(x) (int)(x).size()
using vi = vector<int>;

constexpr int INF = 1000000000;

int main() {
    fastio;
    string text;
    int k;
    cin >> text >> k;

    vector<array<int, 26>> nxt(1);
    nxt[0].fill(0);
    vi endNode(k), patLen(k);

    rep(i, 0, k) {
        string p;
        cin >> p;
        patLen[i] = sz(p);
        int u = 0;
        for (char ch : p) {
            int c = ch - 'a';
            if (!nxt[u][c]) {
                nxt[u][c] = sz(nxt);
                array<int, 26> node{};
                nxt.pb(node);
            }
            u = nxt[u][c];
        }
        endNode[i] = u;
    }

    int nodes = sz(nxt);
    vi fail(nodes, 0), order;
    order.reserve(nodes);
    queue<int> q;

    rep(c, 0, 26) {
        if (nxt[0][c]) {
            q.push(nxt[0][c]);
        }
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.pb(u);
        rep(c, 0, 26) {
            int v = nxt[u][c];
            if (v) {
                fail[v] = nxt[fail[u]][c];
                q.push(v);
            } else {
                nxt[u][c] = nxt[fail[u]][c];
            }
        }
    }

    vi firstEnd(nodes, INF);
    int u = 0;
    rep(i, 0, sz(text)) {
        u = nxt[u][text[i] - 'a'];
        if (firstEnd[u] == INF) firstEnd[u] = i + 1;
    }

    per(i, sz(order) - 1, 0) {
        int cur = order[i];
        firstEnd[fail[cur]] = min(firstEnd[fail[cur]], firstEnd[cur]);
    }

    rep(i, 0, k) {
        int pos = firstEnd[endNode[i]];
        if (pos == INF) cout << -1 << '\n';
        else cout << pos - patLen[i] + 1 << '\n';
    }

    return 0;
}

#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define pb push_back
#define sz(x) (int)(x).size()
using vi = vector<int>;

int main() {
    fastio;
    string text;
    int k;
    cin >> text >> k;

    vector<array<int, 26>> nxt(1);
    nxt[0].fill(0);
    vi endNode(k);

    rep(i, 0, k) {
        string p;
        cin >> p;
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

    vector<uint8_t> seen(nodes, 0);
    int u = 0;
    for (char ch : text) {
        u = nxt[u][ch - 'a'];
        seen[u] = 1;
    }

    per(i, sz(order) - 1, 0) {
        int cur = order[i];
        if (seen[cur]) seen[fail[cur]] = 1;
    }

    rep(i, 0, k) {
        cout << (seen[endNode[i]] ? "YES\n" : "NO\n");
    }

    return 0;
}

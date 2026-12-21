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
    int n, m;
    cin >> n >> m;

    vector<vi> adj(n + 1), radj(n + 1);
    vi indeg(n + 1, 0);
    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
        radj[b].pb(a);
        ++indeg[b];
    }

    vi ord;
    ord.reserve(n);
    queue<int> q;
    rep(i, 1, n + 1) {
        if (indeg[i] == 0) q.push(i);
    }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        ord.pb(u);
        for (int v : adj[u]) {
            if (--indeg[v] == 0) q.push(v);
        }
    }

    vi inS(n + 1, 0);
    vi sList;
    sList.reserve(n + 1);
    inS[0] = 1;
    sList.pb(0);

    vi jumpFrom(n, -1);

    rep(i, 1, n) {
        int prevV = ord[i - 1];
        int curV = ord[i];
        bool hasDirect = false;
        int witness = inS[0] ? 0 : -1;
        for (int u : radj[curV]) {
            if (u == prevV) hasDirect = true;
            if (witness == -1 && inS[u]) witness = u;
        }
        jumpFrom[i] = witness;

        if (!hasDirect) {
            for (int x : sList) inS[x] = 0;
            sList.clear();
        }
        if (witness != -1 && !inS[prevV]) {
            inS[prevV] = 1;
            sList.pb(prevV);
        }
        if (sList.empty()) {
            cout << "NO\n";
            return 0;
        }
    }

    int end1 = ord[n - 1];
    int end2 = sList[0];
    vi prevNode(n + 1, 0);
    int x = end2;
    per(i, n - 1, 1) {
        if (x == ord[i - 1]) {
            prevNode[ord[i]] = jumpFrom[i];
            x = jumpFrom[i];
        } else {
            prevNode[ord[i]] = ord[i - 1];
        }
    }

    auto buildPath = [&](int tail) {
        vi path;
        for (int cur = tail; cur != 0; cur = prevNode[cur]) path.pb(cur);
        reverse(all(path));
        return path;
    };

    vi p1 = buildPath(end1);
    vi p2 = buildPath(end2);

    cout << "YES\n";
    cout << sz(p1);
    for (int v : p1) cout << ' ' << v;
    cout << '\n';
    cout << sz(p2);
    for (int v : p2) cout << ' ' << v;
    cout << '\n';
    return 0;
}

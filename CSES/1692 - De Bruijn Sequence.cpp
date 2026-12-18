#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
using vi = vector<int>;

int main() {
    fastio;
    int n;
    cin >> n;

    if (n == 1) {
        cout << "01\n";
        return 0;
    }

    int nodes = 1 << (n - 1);
    int mask = nodes - 1;
    vi ptr(nodes, 0);
    vi stNode, stBit;
    string bits;

    stNode.pb(0);
    stBit.pb(-1);

    while (!stNode.empty()) {
        int u = stNode.back();
        if (ptr[u] < 2) {
            int b = ptr[u]++;
            int v = ((u << 1) | b) & mask;
            stNode.pb(v);
            stBit.pb(b);
        } else {
            if (stBit.back() != -1) bits.pb(char('0' + stBit.back()));
            stNode.pop_back();
            stBit.pop_back();
        }
    }

    reverse(all(bits));
    cout << string(n - 1, '0') << bits << '\n';
    return 0;
}
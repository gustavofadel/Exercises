#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;
using vll = vector<ll>;
using pii = pair<int, int>;

struct CustomHash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }
    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};

int main() {
    fastio;
    int n;
    ll x;
    cin >> n >> x;

    vll a(n);
    rep(i, 0, n) cin >> a[i];

    unordered_map<ll, pii, CustomHash> pairSum;
    pairSum.reserve(n * n / 2 + 1);

    rep(i, 0, n) {
        rep(j, i + 1, n) {
            ll rem = x - a[i] - a[j];
            auto it = pairSum.find(rem);
            if (it != pairSum.end()) {
                cout << it->second.first + 1 << ' ' << it->second.second + 1 << ' ' << i + 1 << ' ' << j + 1 << '\n';
                return 0;
            }
        }
        rep(k, 0, i) {
            pairSum[a[k] + a[i]] = {k, i};
        }
    }

    cout << "IMPOSSIBLE\n";
    return 0;
}
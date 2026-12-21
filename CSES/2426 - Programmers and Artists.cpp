#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (b) - 1; i >= (a); --i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

struct Person {
    ll x, y;
};

int main() {
    fastio;
    int a, b, n;
    cin >> a >> b >> n;
    vector<Person> p(n);
    rep(i, 0, n) cin >> p[i].x >> p[i].y;

    sort(all(p), [](const Person& u, const Person& v) {
        return (u.x - u.y) > (v.x - v.y);
    });

    vll pref(n + 1, 0), suff(n + 1, 0);
    if (a > 0) {
        priority_queue<ll, vll, greater<ll>> pq;
        ll sum = 0;
        rep(i, 0, n) {
            pq.push(p[i].x);
            sum += p[i].x;
            if (sz(pq) > a) {
                sum -= pq.top();
                pq.pop();
            }
            pref[i + 1] = sum;
        }
    }

    if (b > 0) {
        priority_queue<ll, vll, greater<ll>> pq;
        ll sum = 0;
        per(i, 0, n) {
            pq.push(p[i].y);
            sum += p[i].y;
            if (sz(pq) > b) {
                sum -= pq.top();
                pq.pop();
            }
            suff[i] = sum;
        }
    }

    ll ans = 0;
    rep(k, a, n - b + 1) {
        ans = max(ans, pref[k] + suff[k]);
    }
    cout << ans << '\n';
    return 0;
}

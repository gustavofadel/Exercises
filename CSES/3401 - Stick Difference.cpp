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

struct Seg {
    ll L, S, F;
};

int main() {
    fastio;
    int n, m;
    cin >> n >> m;
    vll a(n);
    ll min_a = LLONG_MAX;
    rep(i, 0, n) {
        cin >> a[i];
        min_a = min(min_a, a[i]);
    }

    vll Rstar(m + 1);
    {
        vi c(n, 1);
        priority_queue<pair<ll, int>> pq;
        rep(i, 0, n) pq.push({a[i], i});
        rep(k, 1, m + 1) {
            int idx = pq.top().second;
            pq.pop();
            ++c[idx];
            pq.push({(a[idx] + c[idx] - 1) / c[idx], idx});
            Rstar[k] = pq.top().first;
        }
    }

    ll limit = 2LL * (n + m);
    vector<Seg> segs;
    {
        ll L_cur = min_a;
        vll q(n);
        ll S = 0;
        rep(i, 0, n) {
            q[i] = a[i] / L_cur;
            S += q[i];
        }
        if (S >= limit) {
            segs.pb({L_cur, S, 0});
        } else {
            vll curF(n);
            priority_queue<pair<ll, int>> pqF, ev;
            rep(i, 0, n) {
                curF[i] = (a[i] + q[i] - 1) / q[i];
                pqF.push({curF[i], i});
                if (q[i] < a[i]) ev.push({a[i] / (q[i] + 1), i});
            }
            while (true) {
                while (pqF.top().first != curF[pqF.top().second]) pqF.pop();
                ll F = pqF.top().first;
                segs.pb({L_cur, S, F});
                if (ev.empty() || ev.top().first == 0) break;
                ll L_next = ev.top().first;
                while (!ev.empty() && ev.top().first == L_next) {
                    int i = ev.top().second;
                    ev.pop();
                    ll nq = a[i] / L_next;
                    S += nq - q[i];
                    q[i] = nq;
                    curF[i] = (a[i] + q[i] - 1) / q[i];
                    pqF.push({curF[i], i});
                    if (q[i] < a[i]) ev.push({a[i] / (q[i] + 1), i});
                }
                L_cur = L_next;
                if (S >= limit) {
                    segs.pb({L_cur, S, 0});
                    break;
                }
            }
        }
    }

    int p1 = 0, p2 = 0;
    deque<int> dq;
    rep(k, 1, m + 1) {
        ll targetS = (ll)n + k;
        while (p1 < sz(segs) && segs[p1].S < targetS) ++p1;
        while (p2 < sz(segs) && segs[p2].F > Rstar[k]) {
            ll val = segs[p2].F - segs[p2].L;
            while (!dq.empty() && segs[dq.back()].F - segs[dq.back()].L >= val) dq.pop_back();
            dq.push_back(p2);
            ++p2;
        }
        while (!dq.empty() && dq.front() < p1) dq.pop_front();
        int sA = max(p1, p2);
        ll best = Rstar[k] - segs[sA].L;
        if (!dq.empty()) best = min(best, segs[dq.front()].F - segs[dq.front()].L);
        if (k > 1) cout << ' ';
        cout << best;
    }
    cout << '\n';
    return 0;
}

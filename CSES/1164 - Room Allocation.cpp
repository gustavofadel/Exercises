#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
using vi = vector<int>;
using pii = pair<int, int>;

struct Customer {
    int arr, dep, idx;
};

int main() {
    fastio;
    int n;
    cin >> n;

    vector<Customer> customers(n);
    rep(i, 0, n) {
        cin >> customers[i].arr >> customers[i].dep;
        customers[i].idx = i;
    }

    sort(all(customers), [](const Customer &a, const Customer &b) {
        if (a.arr != b.arr) return a.arr < b.arr;
        return a.dep < b.dep;
    });

    priority_queue<pii, vector<pii>, greater<pii>> pq;
    vi ans(n);
    int rooms = 0;

    for (const auto &c : customers) {
        int room;
        if (!pq.empty() && pq.top().first < c.arr) {
            room = pq.top().second;
            pq.pop();
        } else {
            room = ++rooms;
        }
        ans[c.idx] = room;
        pq.push({c.dep, room});
    }

    cout << rooms << '\n';
    rep(i, 0, n) cout << ans[i] << (i + 1 == n ? '\n' : ' ');
    return 0;
}
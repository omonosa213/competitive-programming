// Restaurant Customers
// https://cses.fi/problemset/task/1619

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define s second
#define pll pair<ll, ll>
#define vpll vector<pll>
#define all(x) x.begin(), x.end()

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vpll events;
    for(int i = 0; i < n; i++){
        ll ar, de; cin >> ar >> de;
        pll pa = {ar, 1};
        pll dpa = {de, -1};
        events.push_back(pa);
        events.push_back(dpa);
    }
    ll ma = -9e18; ll cnt = 0;
    sort(all(events));
    for(int i = 0; i < 2*n; i++){
        pll cand = events[i];
        cnt += cand.s;
        ma = max(ma, cnt);
    }
    cout << ma << "\n";
}

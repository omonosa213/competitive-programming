// Reading Books
// https://cses.fi/problemset/task/1631

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    ll ma = -9e18;
    vl a; ll total = 0;
    for(int i = 0 ; i < n; i++){
        ll c; cin >> c;
        a.push_back(c);
        total += c;
        ma = max(ma, c);
    }
    ll ans = max(2*ma, total);
    cout << ans << "\n";
}

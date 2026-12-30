// Count Interval
// https://atcoder.jp/contests/abc233/tasks/abc233_d

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, k; cin >> n >> k;
    vl a(n); for(ll & y : a) cin >> y;
    vl pref(n+1);
    for(int i = 1; i <= n; i++){
        pref[i] = pref[i-1] + a[i-1];
    }
    map<ll,ll> mp; mp[0] = 1;
    ll cnt = 0;
    for(int r = 1; r <= n; r++){
        ll pref_cand = pref[r];
        ll look_for = pref_cand - k;
        cnt += mp[look_for];
        mp[pref_cand] += 1;
    }
    cout << cnt;
}

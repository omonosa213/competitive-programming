// Subarray Sums II
// https://cses.fi/problemset/task/1661

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, total; cin >> n >> total;
    vl a(n); for(ll & y: a) cin >> y;
    map<ll,ll> mp; mp[0] = 1;
    ll running_sum = 0;
    ll cnt = 0;
    for(int i = 0 ; i < n; i++){
        running_sum += a[i];
        cnt+= mp[running_sum - total];
        mp[running_sum]+=1;
    }

    cout << cnt << "\n";
}

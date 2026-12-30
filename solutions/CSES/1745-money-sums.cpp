// Money Sums
// https://cses.fi/problemset/task/1745

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define vb vector<bool>

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vl a(n); for(ll & y : a) cin >> y;
    vb dp(1e5 + 1); dp[0] = true;
    set<ll> ans;
    for(ll element : a){
        for(int i = 1e5; i - element >= 0; i--){
            if(dp[i - element]){
                dp[i] = true;
                ans.insert(i);
            }
        }

    }
    cout << ans.size() << "\n";
    for(ll element : ans){
        cout << element << " ";
    }
}

// Slimes
// https://atcoder.jp/contests/dp/tasks/dp_n

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define vll vector<vl>

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vl a(n); for(ll & y: a) cin >> y;
    vll dp(n + 1, vl(n + 1, 9e18));

    for(int i = 0; i <= n; i++){
        dp[i][i] = 0;
    }
    vl pref(n+1);
    for(int i = 1; i<= n; i++){
        pref[i] = pref[i-1] + a[i-1];
    }

    for(int len = 2; len <= n; len ++){
        for(int l = 1; l + len - 1 <= n; l++){
            ll r = l + len - 1;
            if(r > n) continue;
            for(int k = l; k < r; k++){
                dp[l][r] = len == 2? a[l-1] + a[r-1] : min(dp[l][r], dp[l][k] + dp[k+1][r] +  pref[r] - pref[l-1]);
            }
        }
    }
    cout << dp[1][n] << "\n";
}

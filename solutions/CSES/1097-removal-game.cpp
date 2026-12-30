// Removal Game
// https://cses.fi/problemset/task/1097

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define f first
#define s second
#define pll pair<ll, ll>

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n ; cin >> n;
    vl a(n); for(ll & y : a) cin >> y;
    vector<vector<pll>> dp(5001, vector<pll>(5001));

    if(n == 1){
        cout << a[0] << "\n";
        return 0;
    }

    vl pref(n+1);
    for(int i = 1; i <= n; i++){
        pref[i] = pref[i-1] + a[i-1];
    }
    for(int len = 2; len <= n; len ++){
        for(int l = 1; l + len - 1 <= n; l++){
            int r = l + len - 1;
            if(len == 2){
                if(a[l-1] > a[r-1]){
                    dp[l][r] = {a[l-1], a[r-1]};
                }
                else{
                    dp[l][r] = {a[r-1], a[l-1]};
                }
            }
            else{
                if(a[l-1] + dp[l+1][r].s > a[r-1] + dp[l][r-1].s){
                    dp[l][r] = {a[l-1] + dp[l+1][r].s, pref[r] - pref[l-1] - (a[l-1] + dp[l+1][r].s)};
                }
                else{
                    dp[l][r] = {a[r-1] + dp[l][r-1].s, pref[r] - pref[l-1] - (a[r-1] + dp[l][r-1].s)};
                }
            }
        }
    }

    cout << dp[1][n].f << "\n";
}

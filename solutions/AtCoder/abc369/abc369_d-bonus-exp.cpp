// Bonus EXP
// https://atcoder.jp/contests/abc369/tasks/abc369_d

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
    vector<vll> dp(n+1, vll(2, vl(2, -1e18)));
    dp[0][0][0] = 0;
    for(int i = 1; i <= n; i++){
        dp[i][0][0] = max(dp[i-1][0][0], dp[i-1][1][0]);
        dp[i][0][1] = max(dp[i-1][0][1], dp[i-1][1][1]);
        dp[i][1][1] = max(dp[i-1][0][0], dp[i-1][1][0]) + a[i-1];
        dp[i][1][0] = max(dp[i-1][0][1], dp[i-1][1][1]) + 2*a[i-1];

    }
    cout << max(dp[n][0][0], max(dp[n][0][1], max(dp[n][1][0], dp[n][1][1]))) << "\n";
}

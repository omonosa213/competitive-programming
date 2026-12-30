// Frog 1
// https://atcoder.jp/contests/dp/tasks/dp_a

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vl a(n); for(ll & y :a) cin >> y;
    vl dp(n+1); dp[2] = abs(a[0]-a[1]);
    for(int i = 3; i <= n; i++){
        ll sum2 = dp[i-2] + abs(a[i-1] - a[i-3]);
        ll sum1 = dp[i-1] + abs(a[i-1] - a[i-2]);
        dp[i] = min(sum2, sum1);

    }
    cout << dp[n] << "\n";
}

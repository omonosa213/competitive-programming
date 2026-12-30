// Vacation
// https://atcoder.jp/contests/dp/tasks/dp_c

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define vll vector<vl>

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vll dp(n+1, vl(3, 0));
    vl a; vl b; vl c;
    for(int i = 0; i < n; i++){
        ll av, bv, cv; cin >> av >> bv >> cv;
        a.push_back(av); b.push_back(bv); c.push_back(cv);
    }
    dp[1][0] = a[0]; dp[1][1] = b[0];  dp[1][2] = c[0];
    for(int i = 2; i <= n; i++){
        dp[i][0] = max(dp[i-1][1], dp[i-1][2]) +  a[i-1];
        dp[i][1] = max(dp[i-1][0], dp[i-1][2]) + b[i-1];
        dp[i][2] = max(dp[i-1][1], dp[i-1][0]) + c[i-1];

    }
    ll ma = -9e18;
    for(int i = 0; i < 3; i++){
        ma = max(ma, dp[n][i]);
    }
    cout << ma << "\n";
}

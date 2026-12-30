// Two Sets II
// https://cses.fi/problemset/task/1093

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>

const ll MOD = 1e9 + 7;

ll powerMod(ll a, ll b, ll m) {
    ll res = 1;
    a %= m;
    while (b > 0) {
        if (b & 1) res = res * a % m;
        a = a * a % m;
        b >>= 1;
    }
    return res;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    ll su = (n * (n+1)) / 2;
    if(su % 2 == 1){
        cout << 0 << "\n";
        return 0;
    }
    vl dp(su + 1); dp[0] = 1;
    for(int i = 1; i < n + 1; i++){
        for(int sum = su; sum - i >= 0; sum--){
            dp[sum] += dp[sum - i]%MOD;
            dp[sum] = dp[sum]%MOD;
        }
    }
    ll idx = su / 2;
    ll ans = dp[idx];
    ll fina = ans% MOD * powerMod(2, MOD - 2, MOD);
    fina = fina % MOD;
    cout << fina << "\n";
}

// Get Everything
// https://atcoder.jp/contests/abc142/tasks/abc142_e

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
    ll n, m; cin >> n >> m;
    ll max_bit = powerMod(2, n, MOD) - 1;
    vl dp(max_bit + 1, 1e18);
    dp[0] = 0;
    for(int i = 0; i < m; i++){
        ll a, b; cin >> a >> b;
        ll bit = 0;
        for(int j = 0; j < b; j++){
            ll c; cin >> c;
            bit += powerMod(2, (c-1), MOD);
        }
        for(int mask = 0; mask <= max_bit; mask++){
            dp[mask | bit] = min(dp[mask | bit], dp[mask] + a);
        }

    }
    if(dp[max_bit] == 1e18){
        cout << -1 << "\n";
    }
    else{
        cout << dp[max_bit] << "\n";
    }
}

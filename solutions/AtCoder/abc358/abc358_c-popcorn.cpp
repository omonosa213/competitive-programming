// Popcorn
// https://atcoder.jp/contests/abc358/tasks/abc358_c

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
    vector<string> a(n); for(string & y : a) cin >> y;
    vl bits;
    for(int i = 0; i < n; i++){
        ll bit = 0;
        for(int j = m - 1; j>= 0; j--){
            if(a[i][m-1-j] == 'o'){
                bit += powerMod(2, j, MOD);
            }
        }
        bits.push_back(bit);
    }
    ll max_bit = powerMod(2, m, MOD) - 1;
    vl dp(max_bit + 1, 1e18);
    dp[0] = 0;
    for(int mask = 0; mask <= max_bit; mask++){
        for(ll bit : bits){
            dp[mask | bit] = min(dp[mask | bit], dp[mask] + 1);
        }
    }
    cout << dp[max_bit];
}

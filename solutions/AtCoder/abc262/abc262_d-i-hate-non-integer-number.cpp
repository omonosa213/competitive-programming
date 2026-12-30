// I Hate Non-integer Number
// https://atcoder.jp/contests/abc262/tasks/abc262_d

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define f first

const ll MOD =  998244353;

ll C(ll n, ll r) {
    static vector<ll> f, g;
    if (f.empty()) {
        ll M = 4e5 + 5;
        f.resize(M); g.resize(M); f[0] = 1;
        for (ll i = 1; i < M; i++) f[i] = f[i - 1] * i % MOD;
        ll e = MOD - 2, b = f[M - 1]; g[M - 1] = 1;
        while (e) { if (e & 1) g[M - 1] = g[M - 1] * b % MOD; b = b * b % MOD; e >>= 1; }
        for (ll i = M - 1; i > 0; i--) g[i - 1] = g[i] * i % MOD;
    }
    if (r < 0 || n < 0 || r > n) return 0;
    return f[n] * g[r] % MOD * g[n - r] % MOD;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vl a(n); for(ll & y : a) cin >> y;
    map<ll,ll> mp;
    ll count = n;
    for(ll length = 2; length <= n; length ++){
        mp.clear();
        for(int i = 0; i < n; i++){
            ll cand = a[i];
            ll md = cand % length;
            mp[md] += 1;
        }
        for(auto & [modulus, value]: mp){
            count += C(value, length);
            count = count % MOD;
        }
    }
    cout << count << "\n";
}

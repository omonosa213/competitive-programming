// Max-Min Sums
// https://atcoder.jp/contests/abc151/tasks/abc151_e

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define f first
#define all(x) x.begin(), x.end()

const ll MOD = 1e9 + 7;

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
    ll n, k; cin >> n >> k;
    vl a(n); for(ll & y: a) cin >> y;
    sort(all(a));
    ll ans = 0;
    for(int i = 0; i < n; i++){
        ll max_c = C(i, k-1);
        ll min_c = C(n - 1 - i, k-1);
        ll change_c = (max_c%MOD - min_c%MOD + MOD)%MOD;
        ll val = (a[i]%MOD + MOD)%MOD;
        ans = ans%MOD + (val * change_c)%MOD;
        ans = ans % MOD;

    }
    cout << ans << "\n";
}

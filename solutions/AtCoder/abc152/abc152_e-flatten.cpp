// Flatten
// https://atcoder.jp/contests/abc152/tasks/abc152_e

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>

const ll MOD = 1e9 + 7;
const ll N = 2e6 + 5;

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

ll spf[N];

void build_spf() {
    iota(spf, spf + N, 0); // sets spf[i] = i
    for (ll i = 2; i * i < N; i++) {
        if (spf[i] == i) { // i is prime
            for (ll j = i * i; j < N; j += i) {
                if (spf[j] == j) {
                    spf[j] = i;
                }
            }
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vl a(n); for(ll & y : a) cin >> y;
    vl max_exp(N);
    build_spf();
    for (ll element : a) {
    ll val = element;
    while (val > 1) {
        ll p = spf[val];
        ll cnt = 0;
        while (val % p == 0) {
            val /= p;
            cnt++;
        }
        max_exp[p] = max(max_exp[p], cnt);
    }

    }
    ll lcem = 1;
    for(int i = 1; i < N; i++){
        lcem = lcem%MOD * powerMod(i, max_exp[i], MOD);
        lcem = lcem % MOD;
    }
    ll su = 0;
    for(ll div : a){
        ll add = (lcem%MOD * powerMod(div, MOD-2, MOD))%MOD;
        su = su%MOD + add % MOD;
        su = su % MOD;
    }
    cout << su << "\n";
}

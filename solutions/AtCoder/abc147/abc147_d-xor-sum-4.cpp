// Xor Sum 4
// https://atcoder.jp/contests/abc147/tasks/abc147_d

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
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    ll n; cin >> n;
    vl a(n); for(ll & y: a) cin >> y;
    ll su = 0;
    for(int i = 0; i <= 62; i++){
        ll ones = 0; ll zeroes = 0;
        for(int j = 0; j < n; j++){
            if((a[j] & 1)==1) ones +=1;
            else zeroes += 1;
            ll modified = a[j] >> 1;
            a[j] = modified;
        }
        ll prod = ones * zeroes;
        ll pow = powerMod(2, i, MOD);
        ll result = ((prod)%MOD * pow%MOD)%MOD;
        su += (result)%MOD;
        su = (su)%MOD;
    }
    cout << su << "\n";
}

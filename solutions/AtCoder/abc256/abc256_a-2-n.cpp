// 2^N
// https://atcoder.jp/contests/abc256/tasks/abc256_a

#include <bits/stdc++.h>
using namespace std;
#define ll long long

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
    ll no = powerMod(2, n, 1e18);
    cout << no << "\n";
}

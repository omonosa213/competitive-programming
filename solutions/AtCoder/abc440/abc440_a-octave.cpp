// Octave
// https://atcoder.jp/contests/abc440/tasks/abc440_a

#include <bits/stdc++.h>
using namespace std;
#define ll long long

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
    ll n; ll p; cin >> n >> p;
    ll result = n * powerMod(2, p, MOD);
    cout << result << "\n";
}

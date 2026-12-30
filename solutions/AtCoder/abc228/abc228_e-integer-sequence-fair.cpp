// Integer Sequence Fair
// https://atcoder.jp/contests/abc228/tasks/abc228_e

#include <bits/stdc++.h>
using namespace std;
#define ll long long

const ll MOD = 998244353;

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
    ll n, b, score; cin >> n >> b >> score;
    ll ft = powerMod(b, n, MOD);
    ll result = powerMod(score, ft, MOD);
    cout << result << "\n";
}

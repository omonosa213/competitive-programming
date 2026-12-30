// Adjacent Tiles
// https://atcoder.jp/contests/arc224/tasks/arc224_b

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define s second

long long isqrt(long long n) {
    long long s = (long long)sqrtl((long double)n);
    while (s > 0 && s*s > n) s--;
    while ((s+1)*(s+1) <= n) s++;
    return s;
}
long long iceil_sqrt(long long n) {
    long long s = isqrt(n);
    return (s * s == n) ? s : s + 1;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll t; cin >> t;
    while(t--){
        ll n; cin >> n;
        ll S = 2*n - iceil_sqrt(4*n);
        cout << S << "\n";

    }
}

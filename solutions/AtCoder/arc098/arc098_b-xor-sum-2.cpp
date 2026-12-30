// Xor Sum 2
// https://atcoder.jp/contests/arc098/tasks/arc098_b

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vl a(n); for(ll & y: a) cin >> y;
    ll l = 0; ll r= 0;
    ll Sum = 0; ll Xor = 0;
    ll count = 0;
    while(r < n){
        Sum += a[r];
        Xor ^= a[r];
        while(Sum != Xor){
            Sum -= a[l];
            Xor ^= a[l];
            l++;
        }

        count += (r - l + 1);
        r++;
    }
    cout << count << "\n";
}

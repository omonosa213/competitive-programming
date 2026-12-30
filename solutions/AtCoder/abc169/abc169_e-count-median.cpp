// Count Median
// https://atcoder.jp/contests/abc169/tasks/abc169_e

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define all(x) x.begin(), x.end()

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vl a; vl b;
    for(int i = 0; i < n; i++){
        ll c, d; cin >> c >> d;
        a.push_back(c);
        b.push_back(d);
    }
    sort(all(a));
    sort(all(b));
    if(n%2 == 1){
        ll amedian = a[n/2];
        ll bmedian = b[n/2];
        cout << bmedian - amedian + 1 << "\n";

    }
    else{
        ll amedian = a[n/2] + a[(n/2)-1];
        ll bmedian = b[n/2] + b[(n/2) - 1];
        cout << bmedian - amedian + 1 << "\n";
    }
}

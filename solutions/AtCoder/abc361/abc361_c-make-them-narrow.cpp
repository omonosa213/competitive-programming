// Make Them Narrow
// https://atcoder.jp/contests/abc361/tasks/abc361_c

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define all(x) x.begin(), x.end()

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, k; cin >> n >> k;
    vl a(n); for(ll & y : a) cin >> y;
    sort(all(a));
    ll min_value = 9e18;
    ll left = 0;
    ll right = n - k - 1;
    while(right < n){
        ll cand = a[right] - a[left];
        min_value = min(min_value, cand);
        left ++;
        right ++;
    }
    cout << min_value << "\n";
}

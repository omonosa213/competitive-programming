// figureskatingjudging
// https://open.kattis.com/problems/figureskatingjudging

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define all(x) x.begin(), x.end()

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, k; cin >> n >> k;
    vl a(n); for(ll & y: a) cin >> y;
    sort(all(a));
    vector<double> pref(n+1);
    vector<double> sq(n+1);
    for(int i = 1; i <= n; i++){
        pref[i] = pref[i-1] + a[i-1];
        sq[i] = sq[i-1] + (a[i-1] * a[i-1]);
    }
    double me = 9e18;
    for(int l = 1; l + k - 1 <= n; l++){
        ll r = l + k - 1;
        double mean = (pref[r] - pref[l-1])/k;
        double result = (k * mean * mean) + (sq[r] - sq[l-1]) - (2 * mean * (pref[r] - pref[l-1]));
        me = min(me, result);
    }

    cout << fixed << setprecision(12) << me << "\n";
}

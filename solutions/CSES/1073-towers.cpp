// Towers
// https://cses.fi/problemset/task/1073

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define all(x) x.begin(), x.end()

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vl a; ll c; cin >> c; a.push_back(c);
    for(int i = 1; i < n; i++){
        ll d; cin >> d;
        auto point = upper_bound(all(a), d);
        if(point == a.end()){
            a.push_back(d);
        }
        else{
            ll p = point - a.begin();
            a[p] = d;
        }
    }
    cout << a.size() << "\n";
}

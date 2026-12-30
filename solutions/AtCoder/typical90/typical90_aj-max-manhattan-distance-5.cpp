// Max Manhattan Distance（★5）
// https://atcoder.jp/contests/typical90/tasks/typical90_aj

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define f first
#define s second
#define pll pair<ll, ll>
#define vpll vector<pll>
#define all(x) x.begin(), x.end()

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll points, queries; cin >> points >> queries;
    vl ua; vl va; vpll pa;
    for(int i = 0; i < points; i++){
        ll x, y; cin >> x >> y;
        pa.push_back({x,y});
        ll u = x + y;
        ll v = x - y;
        ua.push_back(u);
        va.push_back(v);
    }
    sort(all(ua)); sort(all(va));
    ll minu = ua[0];  ll maxu = ua[ua.size()-1];
    ll minv = va[0];  ll maxv = va[va.size()-1];
    for(int i = 0; i < queries; i++){
        ll index; cin >> index;
        ll id = index - 1;
        pll pai = pa[id];
        ll u = pai.f + pai.s;
        ll v = pai.f - pai.s;
        ll ans = max(abs(maxu - u), max(abs(maxv-v), max(abs(minv-v), abs(minu - u))));
        cout << ans << "\n";
    }
}

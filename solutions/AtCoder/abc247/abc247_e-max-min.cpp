// Max Min
// https://atcoder.jp/contests/abc247/tasks/abc247_e

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, X, Y; cin >> n >> X >> Y;
    vl a(n); for(ll & y : a) cin >> y;
    ll Wall = -1;
    ll lastX = -1;
    ll lastY = -1;
    ll ans = 0;
    for(int i = 0; i < n; i++){
        if(a[i] > X || a[i] < Y) Wall = i;
        if(a[i]==X) lastX= i;
        if(a[i]==Y) lastY = i;

        ans+= max(0LL, min(lastX,lastY) - Wall);

    }
    cout << ans << "\n";
}

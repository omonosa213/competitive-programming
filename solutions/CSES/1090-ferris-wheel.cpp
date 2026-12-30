// Ferris Wheel
// https://cses.fi/problemset/task/1090

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define all(x) x.begin(), x.end()

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, w; cin >> n >> w;
    vl a(n); for(ll & y: a) cin >> y;
    sort(all(a));
    ll lp = 0; ll rp = n-1; ll gondolas = 0;
    while(lp <= rp){
        if(lp == rp){
            if(a[lp] <= w) gondolas+=1;
            lp+=1;
            rp-=1;
        }
        else if(a[lp] + a[rp] <= w){
            gondolas+=1;
            lp += 1;
            rp -=1;
        }
        else{
            if(a[rp] <= w) gondolas+=1;
            rp--;
        }
    }
    cout << gondolas << "\n";
}

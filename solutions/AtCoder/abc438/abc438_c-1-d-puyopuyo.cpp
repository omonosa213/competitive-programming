// 1D puyopuyo
// https://atcoder.jp/contests/abc438/tasks/abc438_c

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define f first
#define s second
#define pll pair<ll, ll>

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vl a(n); for(ll & y : a) cin >> y;
    deque<pll> pq;
    for(int i = 0; i < n; i++){
        if(pq.empty()){
            pll add = {a[i], 1};
            pq.push_front(add);
            continue;
        }
        pll pu = pq.front();

        ll cur = a[i];

        if(pu.s == 3 && cur == pu.f){
            for(int i = 0; i < 3; i++){
                pq.pop_front();
            }
            continue;
        }
        if(pu.f == cur){
            pll add = {cur, pu.s + 1};
            pq.push_front({add});
        }
        else{
            pll add = {cur, 1};
            pq.push_front({add});
        }

    }
    cout << pq.size() << "\n";
}

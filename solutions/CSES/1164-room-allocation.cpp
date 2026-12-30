// Room Allocation
// https://cses.fi/problemset/task/1164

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
    ll n; cin >> n;
    vpll a;
    priority_queue<pll, vector<pll>, greater<pll>> pq;
    for(int i = 0; i < n; i++){
        ll c; ll d; cin >> c >> d;
        pll pa = {c,d};
        a.push_back(pa);
        if(i == 0)pq.push({d,1});
    }
    vl siz; siz.push_back(1);
    sort(all(a));
    for(int i = 1; i < n; i++){
        pll cand = a[i];
        ll arrival = cand.f; ll departure = cand.s;
        if(arrival > pq.top().f){
            pll prev_top = pq.top();
            pq.pop();
            pq.push({departure, prev_top.s});
            siz.push_back(prev_top.s);
        }
        else{
            pll prev_top = pq.top();
            pq.push({departure, pq.size()});
            siz.push_back(pq.size());
        }
    }

    cout << pq.size() << "\n";
    for(ll element : siz){
        cout << element << " ";
    }
}

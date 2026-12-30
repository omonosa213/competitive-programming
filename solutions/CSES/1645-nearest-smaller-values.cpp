// Nearest Smaller Values
// https://cses.fi/problemset/task/1645

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define f first
#define s second
#define pll pair<ll, ll>
#define vpll vector<pll>

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vl a;
    for(int i = 0; i < n; i++){
        ll c; cin >> c;
        a.push_back(c);
    }
    vpll stk; stk.push_back({0,0});
    vl ans;
    for(int i = 0; i < n; i++){
        ll pos = i + 1;
        pll pa = {a[i], pos};
        while(stk.back().f >= a[i]){
            stk.pop_back();
        }
        ans.push_back(stk.back().s);
        stk.push_back(pa);
    }
    for(ll element : ans){
        cout << element << " ";
    }
    cout << "\n";
}

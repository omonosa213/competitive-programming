// Maximum Subarray Sum II
// https://cses.fi/problemset/task/1644

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, a, b; cin >> n >> a >> b;
    vl ar(n); for(ll & y : ar) cin >> y;
    vl pref(n+1);
    for(int i = 1; i <= n; i++){
        pref[i] = pref[i-1] + ar[i-1];
    }
    map<ll,ll> mp;
    ll left_pointer = 0;
    mp[left_pointer] = pref[left_pointer]; ll mine = -9e18;
    multiset<ll> mst; mst.insert(pref[left_pointer]); ll maxe = -9e18; ll smallest = 0;
    for(int i = a; i <= n; i++){
        if(!mp.empty()){
            smallest = mp.begin()->first;
        }
        if((i - smallest) > b){
            mst.erase(mst.find(pref[smallest]));
            mp.erase(mp.begin());
        }
        mine = *mst.begin();
        maxe = max(maxe, pref[i] - mine);
        left_pointer += 1;
        mp[left_pointer] = pref[left_pointer];
        mst.insert(pref[left_pointer]);
    }
    cout << maxe << "\n";
}

// Distinct Values Subarrays II
// https://cses.fi/problemset/task/2428

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, k; cin >> n >> k;
    vl a(n); for(ll & y: a) cin >> y;
    map<ll,ll> mp;
    ll left = 0; ll right = 0;
    ll cnt = 0;
    while(right < n){
        mp[a[right]] +=1;
        while(mp.size() > k){
            mp[a[left]]-=1;
            if(mp[a[left]] == 0) mp.erase(a[left]);
            left += 1;
        }
        cnt += (right - left) + 1;
        right += 1;
    }
    cout << cnt << "\n";
}

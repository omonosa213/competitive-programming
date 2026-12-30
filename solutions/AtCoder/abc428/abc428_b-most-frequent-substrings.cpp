// Most Frequent Substrings
// https://atcoder.jp/contests/abc428/tasks/abc428_b

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define s second

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; ll k; cin >> n >> k;
    string s; cin >> s;
    map<string, ll> mp;
    ll me = -9e18;
    for(int i = 0; i + k - 1 < n; i++){
        string cand = "";
        for(int j = i; j < i + k; j++){
            cand += s[j];
        }
        mp[cand]+= 1;
        me = max(me, mp[cand]);
    }
    cout << me << "\n";
    for(auto & [cand, value] : mp){
        if(value == me){
            cout << cand << " ";
        }
    }
}

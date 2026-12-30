// Strings of Impurity
// https://atcoder.jp/contests/abc138/tasks/abc138_e

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define s second
#define all(x) x.begin(), x.end()

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string s; cin >> s;
    string t; cin >> t;
    map<char, vl> mp;
    for(int i = 0; i < s.size(); i++){
        mp[s[i]].push_back(i+1);
    }
    bool works = true;
    for(int i = 0; i < t.size(); i++){
        if(!mp.count(t[i])){
            works = false;
            break;
        }
    }
    if(!works){
        cout << -1 << "\n";
        return 0;
    }
    ll last_idx = -1;
    ll mult = 0;
    for(int i = 0; i < t.size(); i++){
        const vl & cvec = mp[t[i]];
        ll li = upper_bound(all(cvec), last_idx) - cvec.begin();
        if(li >= cvec.size()){
            last_idx = cvec[0];
            mult += s.size();
        }
        else{
            last_idx = cvec[li];
        }
    }
    ll ans = mult + last_idx;
    cout << ans  << "\n";
}

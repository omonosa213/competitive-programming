// Smallest Subsequence（★5）
// https://atcoder.jp/contests/typical90/tasks/typical90_f

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define vll vector<vl>
#define s second
#define all(x) x.begin(), x.end()

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; ll k; cin >> n >> k;
    string s; cin >> s;
    map<char, vl> mp;
    vll pos(26);
    for(int i = 0; i < n; i++){
        mp[s[i]].push_back(n-1-i);
        char c = s[i];
        int x = c - 'a';
        pos[x].push_back(i);
    }
    string ans= "";
    ll current_pos = -1;
    ll left = k;
    for(int i = 0; i < k; i++){
        bool state = false;
        for(char ch = 'a'; ch <= 'z'; ch++){
            ll idx = upper_bound(all(pos[ch - 'a']),current_pos) - pos[ch - 'a'].begin();
            if(idx == pos[ch - 'a'].size()) continue;
            const vl &    length_array = mp[ch];
            if(length_array[idx] >= left - 1){
                ans += ch;
                left -= 1;
                current_pos = pos[ch - 'a'][idx];
                state = true;
            }
            if(state) break;

        }
    }
    cout << ans << "\n";
}

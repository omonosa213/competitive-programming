// Colorful Bracket Sequence
// https://atcoder.jp/contests/abc394/tasks/abc394_d

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define s second

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string s; cin >> s;
    if(s.size() % 2== 1){
        cout << "No" << "\n";
        return 0;
    }
    map<char, ll> mp;
    mp['['] = 1;
    mp['('] = 2;
    mp['<'] = 3;
    mp[']'] = -1;
    mp[')'] = -2;
    mp['>'] = -3;
    deque<ll> q;
    bool state = true;
    for(char c : s){
        if(c == '[' || c== '(' || c == '<'){
            q.push_front(mp[c]);
        }
        else{
            if(q.empty()){
                state = false;
                break;
            }
            ll u = q.front();
            q.pop_front();

            if(u != -mp[c]){
                state = false;
                break;
            }
        }
    }
    if(!state){
        cout << "No" << "\n";
        return 0;
    }
    vl start(s.size() + 1);
    vl change(s.size() + 1);
    for(int i = 1; i <= s.size(); i++){
        char c = s[i-1];
        start[i] = start[i-1] + mp[c];
        change[i] = min(change[i-1], start[i]);
    }
    if(start[s.size()] == 0 && change[s.size()]== 0){
        cout << "Yes" << "\n";
    }
    else{
        cout << "No" << "\n";
    }
}

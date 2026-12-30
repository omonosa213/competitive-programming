// Similar String
// https://atcoder.jp/contests/abc303/tasks/abc303_a

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define s second

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    string s, t; cin >> s >> t;
    bool state = true;
    for(int i = 0; i < n; i++){
        if((s[i] == '1' && t[i] == 'l') || (s[i] == 'l' && t[i] == '1')) continue;
        else if((s[i] == '0' && t[i] == 'o') || (s[i] == 'o' && t[i] == '0')) continue;
        else if(s[i] != t[i]){
            state = false;
            break;
        }
    }
    if(state){
        cout << "Yes" << "\n";
    }
    else{
        cout << "No" << "\n";
    }
}

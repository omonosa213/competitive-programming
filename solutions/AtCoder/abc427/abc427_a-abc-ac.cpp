// ABC -> AC
// https://atcoder.jp/contests/abc427/tasks/abc427_a

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define s second

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string s; cin >> s;
    ll mid = s.size() / 2;
    string ans = "";
    for(int i = 0; i < s.size(); i++){
        if(i == mid) continue;
        else{
            ans+=s[i];
        }
    }
    cout << ans << "\n";
}

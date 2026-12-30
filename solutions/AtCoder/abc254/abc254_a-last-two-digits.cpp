// Last Two Digits
// https://atcoder.jp/contests/abc254/tasks/abc254_a

#include <bits/stdc++.h>
using namespace std;
#define s second

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string s; cin >> s;
    string ans = "";
    for(int i = 1; i >= 0; i--){
        ans += s[s.size()-1-i];
    }
    cout << ans << "\n";
}

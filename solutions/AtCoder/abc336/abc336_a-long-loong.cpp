// Long Loong
// https://atcoder.jp/contests/abc336/tasks/abc336_a

#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    string ans = "L";
    for(int i = 0; i < n; i++){
        ans += "o";
    }
    ans += "n";
    ans += "g";
    cout << ans << "\n";
}

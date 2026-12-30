// Count Takahashi
// https://atcoder.jp/contests/abc359/tasks/abc359_a

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define s second

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    string a = "Aoki";
    ll cnt = 0;
    for(int i = 0; i < n; i++){
        string s; cin >> s;
        if(s != a) cnt+= 1;

    }
    cout << cnt << "\n";
}

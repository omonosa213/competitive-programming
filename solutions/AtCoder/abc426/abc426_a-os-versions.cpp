// OS Versions
// https://atcoder.jp/contests/abc426/tasks/abc426_a

#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string X; cin >> X;
    string Y; cin >> Y;
    map<string, ll> mp;
    mp["Ocelot"] = 0;
    mp["Serval"] = 1;
    mp["Lynx"] = 2;
    if(mp[X] < mp[Y]){
        cout << "No" << "\n";
    }
    else{
        cout << "Yes" << "\n";
    }
}

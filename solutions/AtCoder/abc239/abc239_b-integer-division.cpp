// Integer Division
// https://atcoder.jp/contests/abc239/tasks/abc239_b

#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    if(n < 0){
        ll absoulte = abs(n);
        ll result = -1 * (absoulte + 9)/10;
        cout << result << "\n";
    }
    else{
        ll result = n / 10;
        cout << result << "\n";
    }
}

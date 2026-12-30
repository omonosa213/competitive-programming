// typo
// https://atcoder.jp/contests/abc221/tasks/abc221_b

#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string a, b; cin >> a >> b;
    ll count = 0;
    for(int i = 0; i < a.size(); i++){
        if(b[i]!= a[i]){
            count += 1;
        }

    }
    if(count <= 2){
        cout << "Yes" << "\n";
    }
    else{
        cout << "No" << "\n";
    }
}

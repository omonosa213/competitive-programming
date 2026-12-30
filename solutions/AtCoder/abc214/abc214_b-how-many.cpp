// How many?
// https://atcoder.jp/contests/abc214/tasks/abc214_b

#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll S, T; cin >> S >> T;
    ll cnt = 0;
    for(int a = 0; a <= S; a++){
        for(int b = 0; b <= S; b++){
            for(int c = 0; c <= S; c++){
                if(a * b * c <= T && (a+b+c <= S)){
                    cnt += 1;

                }

            }
        }
    }
    cout << cnt << "\n";
}

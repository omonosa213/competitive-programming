// Attach 00
// https://atcoder.jp/contests/arc224/tasks/arc224_a

#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll t; cin >> t;
    while(t--){
        ll n; cin >> n;
        ll ans = n * 100;
        for(ll i = n; i <= ans; i = i + n){
            string cand = to_string(i);
            bool state = false;

            for(int j = 1; j < cand.size(); j++){
                if(cand[j] == '0' && cand[j-1] == '0'){
                    ans = min(ans, i);
                    state = true;
                }
            }
            if(state){

                break;
            }
        }
        cout << ans << "\n";
    }
}

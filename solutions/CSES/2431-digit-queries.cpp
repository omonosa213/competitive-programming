// Digit Queries
// https://cses.fi/problemset/task/2431

#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    for(int i = 0; i < n; i++){
        ll sp = 0; ll spa = 9;
        ll T = 9;
        ll digits_count = 1;
        ll A; cin >> A;
        ll val = A;
        while(T < val){
            //check boundaries(9,99..)
            val -= T;
            sp += spa;
            spa *= 10;
            digits_count += 1;
            T = spa *(digits_count);
        }
        ll num_add = val / digits_count;
        ll remaining_distance = val % digits_count;
        ll result = sp + num_add;
        if(remaining_distance == 0){
            cout << result % 10 << "\n";
        }
        else{
            ll rr = result + 1;
            string rs = to_string(rr);
            cout << rs[remaining_distance - 1] << "\n";
        }
    }
}

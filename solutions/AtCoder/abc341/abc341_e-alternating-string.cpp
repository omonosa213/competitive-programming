// Alternating String
// https://atcoder.jp/contests/abc341/tasks/abc341_e
// Independent invariant and ordered-set algorithm; AI-assisted boundary-index debugging.
// Reconstructed from the original practice source and the three confirmed indexing fixes.
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vb vector<bool>

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, q; cin >> n >> q;
    string s; cin >> s;
    vb valid(n + 1, true);
    set<ll> false_set;
    ll check_number;
    for(int i = 2; i < n + 1; i++){
        if(s[i-1] == s[i-2]){
            valid[i] = false;
            false_set.insert(i);
        }
    }

    for(int i = 0; i < q; i++){
        ll type, left, right; cin >> type >> left >> right;
        if(type == 1){
            ll r = right + 1;
            ll l = left;
            if(r < n + 1 && valid[r] == true){
                valid[r] = false;
                false_set.insert(r);
            }
            else if(r < n + 1 && valid[r] == false){
                valid[r] = true;
                if(false_set.count(r)){
                   false_set.erase(r);
                }
            }
            if(l > 1 && valid[l] == true ){
                valid[l] = false;
                false_set.insert(l);
            }
            else if(l > 1 && valid[l] == false){
                valid[l] = true;
                if(false_set.count(l)){
                   false_set.erase(l);
                }
            }
        }
        else{
            if(false_set.empty()){
                cout << "Yes" << "\n";
                continue;
            }
            auto point = false_set.upper_bound(right);
            auto prev_point = (point == false_set.begin()) ? point : prev(point);
            check_number = *prev_point;
            if((left < check_number) && (check_number <= right)){
                cout << "No" << "\n";
            }
            else{
                cout << "Yes" << "\n";
            }
        }
    }
}

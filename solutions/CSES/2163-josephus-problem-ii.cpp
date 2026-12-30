// Josephus Problem II
// https://cses.fi/problemset/task/2163

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>    
using namespace std;
using namespace __gnu_pbds;
#define ll long long

typedef tree<ll, null_type, less<ll>, rb_tree_tag,
             tree_order_statistics_node_update> ordered_set;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ordered_set os;
    ll n, k; cin >> n >> k;
    for(int i= 0; i < n; i++){
        os.insert(i+1);
    }
    ll idx = 0;
    while(!os.empty()){
        idx = (idx + k) % (os.size());
        ll child = *os.find_by_order(idx);
        cout << child << " ";
        os.erase(child);
    }
}

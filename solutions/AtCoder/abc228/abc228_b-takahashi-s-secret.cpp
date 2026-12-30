// Takahashi's Secret
// https://atcoder.jp/contests/abc228/tasks/abc228_b

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define vb vector<bool>

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, X; cin >> n >> X;
    vl a; a.push_back(0);
    for(int i = 0; i < n; i++){
        ll c; cin >> c;
        a.push_back(c);
    }
    vb visited(n+1, false);
    visited[X] = true;
    bool cont = true;
    ll tally = 1;
    ll index = X;
    while(cont){
        ll friend_to_tell = a[index];
        if(!visited[friend_to_tell]){
            visited[friend_to_tell] = true;
            index = friend_to_tell;
            tally += 1;
        }
        else{
            cont = false;
        }
    }

    cout << tally << "\n";
}

// LRUD Instructions 2
// https://atcoder.jp/contests/abc291/tasks/abc291_c

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define f first
#define s second
#define pll pair<ll, ll>

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    string s; cin >> s;
    set<pll> pst;
    pll start_coordinate = {0,0};
    pst.insert(start_coordinate);
    bool state = true;
    for(int i = 0; i < n; i++){
        if(s[i] == 'R'){
            start_coordinate = {start_coordinate.f + 1, start_coordinate.s};
            if(pst.count(start_coordinate)){
                state = false;
            }
            pst.insert(start_coordinate);
        }
        else if(s[i] == 'L'){
            start_coordinate = {start_coordinate.f - 1, start_coordinate.s};
            if(pst.count(start_coordinate)){
                state = false;
            }
            pst.insert(start_coordinate);

        }
        else if(s[i] == 'U'){
            start_coordinate = {start_coordinate.f, start_coordinate.s + 1};
            if(pst.count(start_coordinate)){
                state = false;
            }
            pst.insert(start_coordinate);
        }
        else if(s[i] == 'D'){
            start_coordinate = {start_coordinate.f, start_coordinate.s - 1};
            if(pst.count(start_coordinate)){
                state = false;
            }
            pst.insert(start_coordinate);
        }
    }

    if(state){
        cout << "No" << "\n";
    }
    else{
        cout << "Yes" << "\n";
    }
}

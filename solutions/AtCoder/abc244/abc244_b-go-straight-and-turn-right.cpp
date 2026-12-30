// Go Straight and Turn Right
// https://atcoder.jp/contests/abc244/tasks/abc244_b

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define s second

const ll N = 2e5 + 5;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    string s; cin >> s;
    string direction = "E";
    ll x = 0;
    ll y = 0;
    for(char dir : s){
        if(dir == 'S'){
            if(direction == "E") x+=1;
            else if(direction == "W") x-=1;
            else if(direction == "N") y+=1;
            else if(direction == "S") y-=1;
        }
        else{
            if(direction == "E") direction = "S";
            else if(direction == "W") direction ="N";
            else if(direction == "N") direction ="E";
            else if(direction == "S") direction = "W";
        }

    }
    cout << x << " " << y << "\n";
}

// Playing Cards Validation
// https://atcoder.jp/contests/abc277/tasks/abc277_b

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define s second

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    set<string> st;
    for(int i = 0; i < n; i++){
        string s; cin >> s;
        st.insert(s);
    }
    if(st.size() < n){
        cout << "No" << "\n";
        return 0;
    }
    set<char> ch_set1;
    set<char> ch_set2;

    ch_set1.insert('H');
    ch_set1.insert('D');
    ch_set1.insert('C');
    ch_set1.insert('S');
    ch_set2.insert('A');
    ch_set2.insert('2');
    ch_set2.insert('3');
    ch_set2.insert('4');
    ch_set2.insert('5');
    ch_set2.insert('6');
    ch_set2.insert('7');
    ch_set2.insert('8');
    ch_set2.insert('9');
    ch_set2.insert('T');
    ch_set2.insert('J');
    ch_set2.insert('Q');
    ch_set2.insert('K');

    bool state = true;

    for(string str : st){
        for(int i = 0; i < 2; i++){
            if(i == 0 && !ch_set1.count(str[i]) || i==1 && !ch_set2.count(str[i])){
                state = false;
                break;
            }

        }
    }
    if(!state){
        cout << "No" << "\n";
    }
    else{
        cout << "Yes" << "\n";
    }
}

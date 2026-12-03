#include <bits/stdc++.h>
using namespace std;
using ll=long long;

signed main() {
    system("g++ -std=c++20 data.cpp -o data");
    system("g++ -std=c++20 std.cpp -o std");
    system("g++ -std=c++20 solve.cpp -o solve");

    int t=1;
    while(1) {
        cout<<"test:"<<t<<'\n';

        system("./data > data.in");
        system("./std < data.in > std.out");
        system("./solve < data.in > solve.out");
        if(system("diff -b solve.out std.out")) {
            cout<<"WA:"<<t<<'\n';
            break;
        }

        t++;
    }
    return 0;
}

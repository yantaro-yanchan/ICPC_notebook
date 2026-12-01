#include <bits/stdc++.h>
using namespace std;

/*
長さnの配列を返す。i番目の要素はs[0..n)とs[i..n)のLCPの長さ
*/
vector<int> z_algorithm(string& s) {
    int n = int(s.size());
    vector<int> z(n);
    z[0] = n;
    for (int i = 1, l = 0, r = 0; i < n; i++) {
        int& k = z[i];
        k = (r <= i ? 0 : min(r - i, z[i - l]));
        while (i + k < n && s[k] == s[i + k]) k++;
        if (r < i + k) l = i, r = i + k;
    }
    return z;
}
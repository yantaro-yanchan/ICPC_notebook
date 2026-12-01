#include <bits/stdc++.h>
using namespace std;
//長さnの文字列strのsuffix arrayを求める。計算量O(nlog^2n)
vector<int> suffix_array(const string& str) {
    int n = str.size();
    vector<int> sa(n + 1), rank(n + 1, -1);  // sa[i] = 辞書順でi番目であるsuffixの開始位置
    iota(sa.begin(), sa.end(), 0);
    for (int i = 0; i < n; i++) rank[i] = str[i];
    int k;
    auto comp = [&](const int& i, const int& j) {
        if (rank[i] != rank[j]) {
            return rank[i] < rank[j];
        } else {
            int ri = i + k <= n ? rank[i + k] : -1;
            int rj = j + k <= n ? rank[j + k] : -1;
            return ri < rj;
        }
    };
    for (k = 1; k <= n; k <<= 1) {
        sort(sa.begin(), sa.end(), comp);
        vector<int> tmp(n + 1, 0);
        for (int i = 0; i < n; i++) {
            tmp[sa[i + 1]] = tmp[sa[i]];
            if (comp(sa[i], sa[i + 1])) tmp[sa[i + 1]]++;
        }
        rank = tmp;
    }
    return sa;
}

/* 
    string s = "missisippi";

    vector<int> sa = suffix_array(s);

    vector<string> answer = {
        "i",
        "ippi",
        "isippi",
        "issisippi",
        "missisippi",
        "pi",
        "ppi",
        "sippi",
        "sisippi",
        "ssisippi",
    };

    assert(sa.size() == answer.size());
    for (int i = 0; i < int(sa.size()); i++) {
        assert(s.substr(sa[i]) == answer[i]);
    }
*/
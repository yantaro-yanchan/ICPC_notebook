#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;

pair<int, int> operator- (const pair<int, int> &a, const pair<int, int> &b) {
    return {a.first - b.first, a.second - b.second};
}

ll cross(pair<int, int> l, pair<int, int> r) {
    return (ll)l.first * r.second - (ll)l.second * r.first;
}

vector<pair<int, int>> Convex_Hull(vector<pair<int, int>> p) {
    sort(p.begin(), p.end());
    int n = p.size();

    vector<pair<int, int>> ch;
    int k = 0;
    for(int i = 0; i < n; ch.push_back(p[i++]), k++) {
        while(k >= 2 && cross(ch[k - 1] - ch[k - 2], p[i] - ch[k - 1]) <= 0) {
            ch.pop_back();
            k--;
        }
    }

    for(int i = n - 2, t = k + 1; i >= 0; ch.push_back(p[i--]), k++) {
        while(k >= t && cross(ch[k - 1] - ch[k - 2], p[i] - ch[k - 1]) <= 0) {
            ch.pop_back();
            k--;
        }
    }

    ch.pop_back();
    k--;
    return ch;
}

ld Convex_Diameter(const vector<pair<int, int>> &p) {
    int n = p.size();
    auto dist = [&](pair<int, int> a, pair<int, int> b) -> ll {
        ll dx = a.first - b.first;
        ll dy = a.second - b.second;
        return dx * dx + dy * dy;
    };

    ll best = 0;
    int j = 1;
    for(int i = 0; i < n; i++) {
        int ni = (i + 1) % n;
        auto e = p[ni] - p[i];
        // 辺 i→ni から最も遠い頂点まで j を進める（面積が増える間）
        while(llabs(cross(e, p[(j + 1) % n] - p[i])) > llabs(cross(e, p[j] - p[i]))) {
            j = (j + 1) % n;
        }   
        best = max({best, dist(p[i], p[j]), dist(p[ni], p[j])});
    }

    ld res = sqrtl(best);
    return res;
}
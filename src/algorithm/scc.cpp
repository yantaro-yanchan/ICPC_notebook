#include<bits/stdc++.h>
using namespace std;
//SCC
//ACLと使いかた一緒
struct SCC {
    int n;
    vector<pair<int, int>> edges;

    template<class E>
    struct csr {
        vector<int> start;
        vector<E> elist;
        csr(int n, const vector<pair<int, E>> &edges) {
            start.resize(n + 1);
            elist.resize(edges.size());
            for(auto e : edges) start[e.first + 1]++;
            for(int i = 1; i <= n; i++) start[i] += start[i - 1];
            auto counter = start;
            for(auto e : edges) elist[counter[e.first]++] = e.second;
        }
    };

    SCC(int n) : n(n) {}

    void add_edge(int from, int to) {
        edges.push_back({from, to});
    }

    //first:強連結成分の個数, second[v]:vが属する強連結成分の番号
    pair<int, vector<int>> scc_ids() {
        auto g = csr<int>(n, edges);
        int now_ord = 0, group_num = 0;
        vector<int> visited, low(n), ord(n, -1), ids(n);
        
        auto dfs = [&](auto dfs, int v) -> void {
            low[v] = ord[v] = now_ord++;
            visited.push_back(v);
            for(int i = g.start[v]; i < g.start[v + 1]; i++) {
                auto to = g.elist[i];
                if(ord[to] == -1) {
                    dfs(dfs, to);
                    low[v] = min(low[v], low[to]);
                } else {
                    low[v] = min(low[v], ord[to]);
                }
            }
            
            if(low[v] == ord[v]) {
                while(true) {
                    int u = visited.back();
                    visited.pop_back();
                    ord[u] = n;
                    ids[u] = group_num;
                    if(u == v) break;
                }
                group_num++;
            }
        };

        for(int i = 0; i < n; i++) {
            if(ord[i] == -1) dfs(dfs, i);
        }

        for(auto &x : ids) x = group_num - 1 - x;
        return {group_num, ids};
    }

    vector<vector<int>> scc() {
        auto ids = scc_ids();
        vector<vector<int>> groups(ids.first);
        for(int i = 0; i < n; i++) groups[ids.second[i]].push_back(i);
        return groups;
    }
};
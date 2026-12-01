#include<bits/stdc++.h>
using namespace std;
using ll = long long;
//フロー(最大流問題) O(VE^2)だが高速なことが多い
struct mf_graph {
    int n;
    vector<vector<vector<ll>>> graph;
    vector<int> dist; //始点からの距離
    vector<int> next; //次に処理する頂点のメモ
    
    mf_graph(int n) : n(n) {
        graph.resize(n);
    }

    void add_edge(int from, int to, ll cap) {
        graph[from].push_back({to, cap, (int)graph[to].size()});
        graph[to].push_back({from, 0, (int)graph[from].size() - 1});
    }

    void bfs(int s) {
        dist.assign(n, -1);
        dist[s] = 0;
        queue<int> que;
        que.push(s);
        while(!que.empty()) {
            int now = que.front();
            que.pop();
            for(auto &to : graph[now]) {
                if(dist[to[0]] < 0 && to[1] > 0) {
                    dist[to[0]] = dist[now] + 1;
                    que.push(to[0]);
                } 
            }
        }
    }

    ll dfs(int v, int t, ll f) {
        if(v == t) return f;
        for(int &i = next[v]; i < graph[v].size(); i++) {
            int to = graph[v][i][0];
            ll &cap = graph[v][i][1];
            int rev = graph[v][i][2];
            if(cap > 0 && dist[v] < dist[to]) {
                ll d = dfs(to, t, min(f, cap));
                if(d > 0) {
                    cap -= d;
                    graph[to][rev][1] += d;
                    return d;
                }
            }
        }
        return 0;
    }

    ll flow(int s, int t) {
        ll fl = 0; //フロー
        while(true) {
            bfs(s);
            if(dist[t] < 0) return fl;
            next.assign(n, 0);
            ll f;
            while((f = dfs(s, t, LLONG_MAX)) > 0) fl += f;
        }
    }
};
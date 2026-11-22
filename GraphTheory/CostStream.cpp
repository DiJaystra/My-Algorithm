/*
计算无负费用环的网络图的最小费用最大流
时间复杂度O(n*m+F*m*log(m))
*/

#include <bits/stdc++.h>
using namespace std;
using ll=long long;

const int MAXN=5e3+5; //最大顶点数
const int MAXM=5e4+5; //最多边数

//点数、边数、源点、汇点
int n,m,s,t;

//链式前向星建图
int head[MAXN],nxt[MAXM<<1],to[MAXM<<1];
//边的流量限制、单位流费用
ll limit[MAXM<<1],cost[MAXM<<1];
//正反边建图，从2开始给边编号
int cntg=1;

//每个点的势能
ll h[MAXN];

//SPFA所用
//节点是否在队列内
bool inque[MAXN];
//入队次数
int times[MAXN];

//当前到每个点的最大流量
ll flow[MAXN];
//最小费用增广路上，每个点的前驱边
int pre[MAXN];
//每轮找增广路dij的距离数组
ll dist[MAXN];

//最大流、最小费用
ll maxFlow=0,minCost=0;

//链式前向星加边
void addEdge(int u,int v,ll w,ll c) {
    nxt[++cntg]=head[u];
    to[cntg]=v;
    limit[cntg]=w;
    cost[cntg]=c;
    head[u]=cntg;
}

//SPFA初始化势能数组
bool spfa() {
    //势能初始化为正无穷
    for(int i=1;i<=n;i++) {
        h[i]=LLONG_MAX;
        inque[i]=false;
        times[i]=0;
    }

    //从源点s跑SPFA
    queue<int> q;
    h[s]=0;
    q.push(s);
    inque[s]=true;
    times[s]=1;

    while(!q.empty()) {
        int u=q.front();q.pop();
        inque[u]=false;
        for(int e=head[u];e>0;e=nxt[e]) {
            int v=to[e];
            ll w=limit[e],c=cost[e];
            //SPFA时，势能数组定义为源点s到该点的最短距离
            if(w>0 && h[u]+c<h[v]) {
                h[v]=h[u]+c;
                if(!inque[v]) {
                    q.push(v);
                    inque[v]=true;
                    if(++times[v]>=n+1) {
                        return true;
                    }
                }
            }
        }
    }
    
    return false;
}

//每次增广，dij找从源点s到汇点t的最短路
void dijkstra() {
    //初始化dist,flow,pre
    for(int i=1;i<=n;i++) {
        dist[i]=LLONG_MAX;
        flow[i]=LLONG_MAX;
        pre[i]=0;
    }

    //优先队列按照当前距离排序
    struct node {
        int u;
        ll d;

        bool operator<(const node &o) const {
            return d>o.d;
        }
    };

    priority_queue<node> pq;
    dist[s]=0;
    pq.push({s,0});

    while(!pq.empty()) {
        auto [u,now]=pq.top();pq.pop();
        if(dist[u]<now) continue;
        for(int e=head[u];e>0;e=nxt[e]) {
            int v=to[e];
            ll w=limit[e];
            //边能走
            if(w>0) {
                //边费用调整为cost[e]+h[u]-h[v]，这是非负的
                ll c=cost[e]+h[u]-h[v];
                //刷新最短距离
                if(dist[u]+c<dist[v]) {
                    dist[v]=dist[u]+c;
                    //更新当前点最大流量
                    flow[v]=min(flow[u],w);
                    //记录前驱边
                    pre[v]=e;
                    pq.push({v,dist[v]});
                }
            }
        }
    }
}

bool ssp() {
    //跑SPFA建立势能数组，如果有负费用环，返回true
    if(spfa()) return true;

    maxFlow=minCost=0;

    dijkstra();
    //当源点还能到汇点
    while(flow[t]!=LLONG_MAX) {
        //增广路的流
        ll f=flow[t];
        maxFlow+=f;
        //调整最短路中所有边的容量
        for(int u=t;u!=s;u=to[pre[u]^1]) {
            int e=pre[u];
            limit[e]-=f;
            limit[e^1]+=f;
            //最小费用+=当前增广路的流*当前边的单位流费用
            minCost+=f*cost[e];
        }
        //每个点的势能进行调整，调整为h[i]+=dist[i]
        for(int i=1;i<=n;i++) {
            if(dist[i]!=LLONG_MAX) {
                h[i]+=dist[i];
            }
        }
        dijkstra();
    }

    return false;
}

signed main() {
    ios::sync_with_stdio(false);cin.tie(0);
    cin>>n>>m>>s>>t;
    for(int i=1;i<=m;i++) {
        int u,v;cin>>u>>v;
        ll w,c;cin>>w>>c;
        addEdge(u,v,w,c);
        //反向边的边容量为0，费用为-c
        addEdge(v,u,0,-c);
    }

    //源点汇点相同，输出-1
    if(s==t) {
        cout<<"-1\n";
        return 0;
    }

    //求最小费用最大流，如有负费用环，输出-1
    if(ssp()) {
        cout<<"-1\n";
        return 0;
    }

    cout<<maxFlow<<' '<<minCost<<'\n';
    return 0;
}

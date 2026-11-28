#include <bits/stdc++.h>
using namespace std;
using ll=long long;

const int MAXN=1e3+5; //最大点数
const int MAXM=5e4+5; //最大边数

int n,m; //点数、边数

//链式前向星
int head[MAXN],nxt[MAXM<<1],to[MAXM<<1];
int cntg=1;

//二分图染色
int color[MAXN];

//记录访问点，防止增广路死循环
bool vis[MAXN];

//只有右部的点会用到这个数组
//match[i]：右部i号点与左部哪个点配对了
//未配对为0
int match[MAXN];

//链式前向星加边
void addEdge(int u,int v) {
    nxt[++cntg]=head[u];
    to[cntg]=v;
    head[u]=cntg;
}

//dfs染色，发现奇环时返回值为false，表示不是二分图
bool dfs(int u) {
    for(int e=head[u];e>0;e=nxt[e]) {
        int v=to[e];
        //未染色的点
        if(color[v]==0) {
            //染相反颜色
            color[v]=3-color[u];
            //dfs深入，如果有奇环，返回false
            if(!dfs(v)) {
                return false;
            }
        }
        //相邻点同色，有奇环
        else if(color[v]==color[u]) {
            return false;
        }
    }
    //未发现奇环
    return true;
}

//寻找增广路
bool augment(int u) {
    for(int e=head[u];e>0;e=nxt[e]) {
        int v=to[e];
        if(vis[v]) continue;
        vis[v]=true;

        if(match[v]==0 || augment(match[v])) {
            match[v]=u;
            return true;
        }
    }
    return false;
}

//匈牙利算法调度
int hungary() {
    int res=0; //最大匹配数
    for(int i=1;i<=n;i++) {
        //规定：左部点颜色为1
        if(color[i]==1) {
            //清空vis
            for(int j=1;j<=n;j++) vis[j]=false;
            //寻找增广路
            if(augment(i)) res++;
        }
    }
    return res;
}

signed main() {
    ios::sync_with_stdio(false);cin.tie(0);
    cin>>n>>m;
    for(int i=1;i<=m;i++) {
        int u,v;cin>>u>>v;
        addEdge(u,v);
        addEdge(v,u);
    }

    //染色
    for(int i=1;i<=n;i++) {
        //不同连通块分别染色
        if(color[i]==0) {
            color[i]=1;
            //发现奇环
            if(!dfs(i)) {
                cout<<"-1\n";
                return 0;
            }
        }
    }

    int ans=hungary();
    cout<<ans<<'\n';
    return 0;
}
#include<bits/stdc++.h>
using namespace std;
#define int long long
#define debug(x) cerr<<#x<<'='<<x<<' '
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int n;
	cin>>n;
	vector<vector<int>>a(n+1,vector<int>(n+1,0));
	vector<int>dep(n+1);
	auto t1=a,t2=a;
	for(int i=1;i<=n;i++)
		for(int j=i;j<=n;j++)
			cin>>a[i][j];
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			int lca=a[1][i]^a[1][j]^a[i][j];
			if(lca==i)dep[j]++,t1[i][j]=1;
			if(lca==j)dep[i]++,t1[j][i]=1;
		}
	}
	queue<int>q;
	q.push(1);
	while(!q.empty()){
		int u=q.front();
		q.pop();
		for(int v=1;v<=n;v++){
			if(t1[u][v]==1){
				dep[v]--;
				if(dep[v]==0){
					t2[u][v]=1;
					q.push(v);
				}
			}
		}
	}
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			if(t2[i][j]==1)
				cout<<i<<' '<<j<<'\n';
		}
	}
	
	return 0;
}

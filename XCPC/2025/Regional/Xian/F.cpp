#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=500000;
int n,t[N+5],a[N+5],ans[N+5];
int dir[N+5];
bool got[N+5];
vector<int> rt[N+5];
struct node{
	int i,t;
	bool operator<(node b)const{
		return t>b.t;
	}
};
int sign(int x){
	if(x>0) return 1;
	else if(x==0) return 0;
	else return -1;
}
void solve(){
	cin>>n;
	for(int i=1;i<=n;i++){
		cin>>t[i];
		rt[t[i]].push_back(i);
	}
	for(int i=1;i<=n;i++){
		cin>>a[i];
		a[i]*=2;
		ans[i]=0;
	}
	priority_queue<node> q;
	for(int i=1;i<=n;i++){
		dir[i]=sign(a[t[i]]-a[i]);
	}
	for(int i=1;i<=n;i++){
		if(sign(dir[t[i]]-dir[i]) == -sign(a[t[i]]-a[i])){
			q.push({i,ans[i]=abs((a[t[i]]-a[i])/(dir[t[i]]-dir[i]))});
		}
	}
	while(!q.empty()){
		node h=q.top();
		q.pop();
		if(ans[h.i]!=h.t || got[h.i]) continue;
		a[h.i]+=dir[h.i]*h.t;
		dir[h.i]=0;
		got[h.i]=1;
//		cout<<h.i<<": "<<ans[h.i]<<" "<<a[h.i]<<endl;
		for(auto o:rt[h.i]){
			if(dir[h.i]==dir[o]) continue;
			if(sign(dir[h.i]-dir[o]) == -sign(a[h.i]-a[o])){
				q.push({o,ans[o]=abs((a[h.i]-a[o])/(dir[h.i]-dir[o]))});
			}
		}
	}
	for(int i=1;i<=n;i++){
		cout<<ans[i]<<" ";
	}
	cout<<"\n";
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t=1;
	while(t--)solve();
	return 0;
}

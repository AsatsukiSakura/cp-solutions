#include<bits/stdc++.h>
using namespace std;
#define debug(x) cerr<<#x<<'='<<x<<' '
#define int long long
const int inf=1e17;
void solve(){
	int n;
	cin>>n;
	vector<int>a(2*n+1,0);
	for(int i=1;i<=n;i++){
		cin>>a[i];
		a[i+n]=a[i];
	} 
	vector<int>f(2*n+1,inf);
	stack<int>st;
	for(int i=1;i<=2*n;i++){
		while(!st.empty()&&a[st.top()]<a[i]){
			f[st.top()]=i-st.top();
			st.pop();}
		st.push(i);
	}
	struct pt{
		int init;
		int now;
	};
	vector<pt>s;
	int mn=*min_element(a.begin()+1,a.end());
	for(int i=1;i<=n;i++){
		if(a[i]==mn)
			s.push_back({i,i});
	}
	while(s.size()>1){
		pt x=*s.begin();
		if(x.now-x.init>=n)
			break;
		pair<int,int>mn={0,inf};
	//	debug("x");
		for(pt x:s){
			if(f[x.now]>mn.first){
				if(f[x.now]>=inf)mn={f[x.now],a[x.now]};
				else mn={f[x.now],a[f[x.now]+x.now]};
			}else if(f[x.now]==mn.first){
				if(f[x.now]!=inf&&a[f[x.now]+x.now]<mn.second)
					mn={f[x.now],a[f[x.now]+x.now]};
			}
		} 
		vector<pt>jump;
		for(pt x:s){
			if(f[x.now]==inf||(f[x.now]==mn.first&&a[f[x.now]+x.now]==mn.second))
				jump.push_back(x);
		}
		s.clear();
		for(pt x:jump){
			if(f[x.now]==inf)s.push_back({x.init,inf});
			else s.push_back({x.init,x.now+f[x.now]});
		}
	}
	int x=(*s.begin()).init;
	vector<int>pre(n+1,0);
	for(int i=x;i<=n-1+x;i++){
		//debug(i);
		pre[i-x+1]=max(pre[i-x],a[i]);
		//debug(a[i]);
		cout<<pre[i-x+1]<<' ';
	}cout<<'\n';
}
signed main(){
	int t;
	cin>>t;
	while(t--){
		solve();
	}
	return 0;
}

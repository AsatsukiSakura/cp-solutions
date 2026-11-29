#include<bits/stdc++.h>
using namespace std;
//QQ:3208554058
//bilibili:111268933
//luogu:225671
//codeforces:AsatsukiSakura
#define debug(x) cerr<<#x<<'='<<x<<' '
using ll=long long;
using pii=pair<int,int>;
const ll mod=998244353;
const ll inf=0x3f3f3f3f;
const double eps=1e-8;
void solve(){
	int x;
	int f=inf;
	cin>>x;
	for(int i=1;i<=244;i++){
		int ans=i-1;
		int dmg=0;
		for(int j=ans+1;j>=1;j--){
			dmg+=j;
			ans++;
			if(dmg>=x)break;
			}
		if(dmg>=x)
			f=min(ans,f);
	}
	cout<<f<<'\n';
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int t;cin>>t;
	while(t--)solve();
	return 0;
}

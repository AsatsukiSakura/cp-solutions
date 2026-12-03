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
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	cin>>n;
	int V=50000;
	vector<int>mu(V+1,0);
	vector<int>prime;
	vector<bool>isprime(V+1,true);
	mu[1]=1;
	for(int i=2;i<=V;i++){
		if(isprime[i]){
			prime.push_back(i);
			mu[i]=-1;
		}
		for(int p:prime){
			if(1ll*i*p>V)break;
			isprime[i*p]=false;
			if(i%p==0){
				mu[i*p]=0;
				break;
			}
			mu[i*p]=mu[i]*mu[p];
		}
	}
	for(int i=1;i<=V;i++){
		mu[i]+=mu[i-1];
	}
	for(int i=1;i<=n;i++){
		int a,b,d;
		cin>>a>>b>>d;
		a/=d,b/=d;
		ll ans=0;
		for(int l=1,r;l<=min(a,b);l=r+1){
			r=min(a/(a/l),b/(b/l));
			ans+=1ll*(mu[r]-mu[l-1])*(a/l)*(b/l);
		}
		cout<<ans<<'\n';
	}
	return 0;
} 

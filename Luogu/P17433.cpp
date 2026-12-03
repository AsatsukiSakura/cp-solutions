#include<bits/stdc++.h>
using namespace std;
//QQ:3208554058
//bilibili:111268933
//luogu:225671
//codeforces:AsatsukiSakura
#define debug(x) cerr<<#x<<'='<<x<<' '
#define int unsigned long long
signed main(){
	int t;
	cin>>t;
	const int V=3e7;
	vector<int>primes,phi(V+1,0);
	vector<bool>isprime(V+1,1);
	phi[1]=1;
	for(int i=2;i<=V;i++){
		if(isprime[i]){
			phi[i]=i-1;
			primes.push_back(i);
		}
		for(int p:primes){
			if(i*p>V)break;
			isprime[i*p]=false;
			if(i%p==0){
				phi[i*p]=p*phi[i];
				break;
			}
			phi[i*p]=phi[p]*phi[i];
		}
	}
	vector<int>pre(V+1,0);
	for(int i=1;i<=V;i++){
		pre[i]=pre[i-1]+phi[i]*i*i*i;
	}
	auto S=[](int x){
		int res=x*(x+1)/2;
		return res*res*res;
	};
	for(int i=1;i<=t;i++){
		int n;
		cin>>n;
		int ans=0;
		for(int l=1,r;l<=n;l=r+1){
			r=n/(n/l);
			ans+=(pre[r]-pre[l-1])*S(n/l);
		}
		cout<<ans<<'\n';
	}
	return 0;
}

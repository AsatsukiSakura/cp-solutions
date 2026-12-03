#include<bits/stdc++.h>
using namespace std;
//QQ:3208554058
//bilibili:111268933
//luogu:225671
//codeforces:AsatsukiSakura
using ll=long long;
using pii=pair<int,int>;
const ll mod=998244353;
const ll inf=0x3f3f3f3f;
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	ll n;
	cin>>n;
	set<ll>ms;
	for(int i=3;i<=60;i++){
		for(int j=2;;j++){
			__int128 res=1;
			for(int k=1;k<=i;k++){
				res*=j;
				if(res>n)break;
			}
			if(res>n)break;
			ll sq=sqrtl(res);
			if(sq*sq==res)continue;
			ms.insert(res);
		}
	}
	cout<<(ll)sqrtl(n)+ms.size()<<'\n';
	return 0;
}

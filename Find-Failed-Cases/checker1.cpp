#include<bits/stdc++.h>
using namespace std;
const int p=7;
bool dp[p+1][p*p];
int cnt[p*p]={0},best=0;
vector<int> a,val;
vector<vector<int>> ans;

bool check(){
	memset(dp,0,sizeof(dp));
	int mod=p*p;
	dp[0][0]=1;
    for(int i:a)
        for(int k=p; k>0; k--)
            for(int r=0; r<mod; r++)
                if(dp[k-1][r]) dp[k][(r+i)%mod]=1;
	for(int i=p; i<mod; i+=p)
		if(dp[p][i]) return true;
	return false;
}

void gen(int start,int distinct){
	if(check()) return;
	if(a.size()>best){
		best=a.size();
		ans.clear();
	}
	if(a.size()==best) ans.push_back(a);
	for(int i=start; i<val.size(); i++){
		int x=val[i],add=(cnt[x]==0);
		if(cnt[x]==p-1 || distinct+add>3) continue;
		a.push_back(x);
		cnt[x]++;
		gen(i,distinct+add);
		cnt[x]--;
		a.pop_back();
	}
}

int main(){
    freopen("res7.txt","w",stdout);
	for(int x=1; x<p*p; x++)
		if(x%p) val.push_back(x);
	gen(0,0);
	printf("Longest failing length: %d\n",best);
	printf("Sharp bound: %d\n",best+1);
	for(auto &v:ans){
		for(int x:v) printf("%d ",x);
		printf("\n");
	}
	return 0;
}
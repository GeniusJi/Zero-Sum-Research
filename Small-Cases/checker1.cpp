#include<bits/stdc++.h>
using namespace std;
const int p=7;
bool dp[p+1][p*p]={0};
int a[2*p+1],cnt[p*p]={0},lastused[p]={0};
vector<int> val;

bool check(){
    memset(dp,0,sizeof(dp));
    int mod=p*p;
    dp[0][0]=1;
    for(int i=0; i<2*p+1; i++)
        for(int k=p; k>0; k--)
            for(int r=0; r<mod; r++)
                if(dp[k-1][r]) dp[k][(r+a[i])%mod]=1;
    for(int i=p; i<mod; i+=p)
        if(dp[p][i]) return true;
    return false;
}

void gen(int pos,int start){
	if(pos==2*p+1){
        if(!check()){
            printf("\nException:");
            for(int i=0; i<2*p+1; i++) printf("%d ",a[i]);
        }
		return;
	}
	for(int i=start;i<val.size();i++){
		int x=val[i],r=x%p;
		if(cnt[x]==p-1) continue;
		if(lastused[r] && lastused[r]!=x) continue;
		a[pos]=x,lastused[r]=x,cnt[x]++;
		gen(pos+1,i);
		if(--cnt[x]==0) lastused[r]=0;
	}
}

int main(){
	for(int x=0;x<p*p;x++)
		if(x%p) val.push_back(x);
	gen(0,0);
    printf("done");
    return 0;
}
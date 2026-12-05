from itertools import combinations_with_replacement
import sys

def check(a,p):
	mod=p*p
	dp=[[0]*mod for i in range(p+1)]
	dp[0][0]=1
	for i in range(2*p+1):
		for k in range(p,0,-1):
			for r in range(mod):
				if dp[k-1][r]:
					dp[k][(r+a[i])%mod]=1
	for r in range(p,mod,p):
		if dp[p][r]:
			return 1
	return 0

p=3
val=[]
for x in range(p*p):
	if x%p!=0:
		val.append(x)
for a in combinations_with_replacement(val,2*p+1):
	print(a)
	if not check(a,p):
		print("No")
		sys.exit(0)
print("Yes")
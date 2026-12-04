MOD = 998244353
n = int(input())
arr = list(map(int, input().split()))
A = [[arr[i]] * n for i in range(n)]
for i in range(n): A[i][i] = (A[i][i] + 1) % MOD

for i in range(n): print(*A[i])
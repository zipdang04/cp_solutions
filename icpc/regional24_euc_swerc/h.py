n = int(input())
names = dict()

for _ in range(n):
    name = input()
    if names.get(name) is None:
        names[name] = 1
    else:
        names[name] += 1

ans = ""; ansCnt = 0
for name in names.keys():
    cnt = names[name]
    if cnt > ansCnt:
        ansCnt, ans = cnt, name
print(ans)
import sys

I, C, P = map(int, input().split())

maxTotal = 3*I - C - P
if maxTotal % 3 != 0 or maxTotal < 0:
    print("No")
    sys.exit(0)
maxTotal //= 3

minDiff = I - P

oke = False
for u in range(0, maxTotal + 1):
    maxX = min(
        maxTotal - u,
        u - minDiff
    )
    if maxX < 0: continue

    if (u + C-I) % 2 != 0: continue
    minX = max(0, (I-C-u) // 2)

    if minX > maxX: continue
    # if maxX-minX > 2: oke = True; break

    oke = True; break
    # for x in range(0, maxX + 1):
    #     if (u+2*x+C-I) % 2 == 0:
    #         oke = True; break
    # if oke: break

print("Yes" if oke else "No")
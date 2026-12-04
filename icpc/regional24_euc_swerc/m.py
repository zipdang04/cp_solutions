s = input()

cnt = 0
for c in s:
    cnt += 1 + (c == 'O')

print(".-" * cnt)



# i     |j-i| min; Hj>Hi
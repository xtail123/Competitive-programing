n,m=map(int,input().split())

rep = pow(n,0.5)
rep = int(rep)
s1 = str(rep)
cur = len(s1)

pot2 = 1
aux = 2*m
while aux :
    pot2 = pot2*10
    aux = aux- 1
val = n*pot2
val = int(val)
x = val
y = (x + 1) // 2
while y < x:
    x = y
    y = (x + val // x) // 2
#print(x)
s = str(x)
for i in range(0,cur):
	print(s[i], end="")
print('.',end="")
for i in range(cur,len(s)):
	print(s[i], end="")
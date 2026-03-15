import sys


def pow_mod(x, y):
    "Calculate (x ** y) % z efficiently."
    number = 1
    while y:
        if y & 1:
            number = number * x
        y >>= 1
        x = x * x
    return number


for line in sys.stdin:
    n, m = [int(i) for i in line.split(" ")]
    #print(n,m)
    cnt1 = 0
    cnt2 = 0
    if m == 0 :
      	print(0,1)
    else:
	    while n%2 == 0 :
	        n = n/2
	        cnt1 = cnt1 + 1
	    while n%5 == 0 :
	        n = n/5
	        cnt2 = cnt2 + 1

	    if n != 1:
	        print("Precision Error")
	    else:
	        p = max(cnt1,cnt2)
	        k = p*m
	        ex1 = k-cnt1*m
	        ex2 = k-cnt2*m
	        #print(ex1,ex2,"\n")
	        ans = pow_mod(2,ex1)*pow_mod(5,ex2)
	        print(k,ans)
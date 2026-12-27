# Independent check of #698 on sampled n: big-integer binomials and gcd (gmpy2), no Kummer.
import random,sys
from gmpy2 import mpz,gcd
from multiprocessing import Pool
M={int(a):int(b) for a,b,_,_ in (l.split() for l in open(sys.argv[1]))}
def m(n):
    best=None; i=2; Ci=mpz(n)*(n-1)//2
    while i<=n//2 and (best is None or (1<<i)<best):
        C=Ci
        for j in range(i+1,n//2+1):
            C=C*(n-j+1)//j
            g=gcd(Ci,C%Ci)
            if best is None or g<best: best=g
        i+=1; Ci=Ci*(n-i+1)//i
    return n,int(best)
if __name__=="__main__":
    random.seed(698)
    S=sorted(set(random.sample(range(10001,100001),40))|{15351,90272})
    bad=0
    with Pool(2) as p:
        for n,v in p.imap(m,S): print(n,v,'OK' if v==M[n] else 'DIFF %d'%M[n],flush=True); bad+=v!=M[n]
    print('checked',len(S),'differences',bad)

import os, json, subprocess, re
truth=json.load(open("how-we-built-it/published_oeis.json"))
nmax=int(os.environ["NMAX"])
count=0
for n in range(3,nmax+1):
 for fam,s1,s3 in ((4,"A364416","A364418"),(3,"A364417","A364438")):
  for p in "AB":
   out=subprocess.check_output([os.path.join(os.environ["BUILD"],p),str(n),str(2*n-fam),"both","3","200","1","0"],text=True,timeout=120)
   d=dict(re.findall(r"(\w+)=([^\s]+)",out))
   assert d["ovf"]=="0",out
   assert d["ans1"]==truth[s1][str(n)] and d["ans3"]==truth[s3][str(n)],out
   count+=1
print("fresh C++ reruns n=3..%d: %d runs OK" % (nmax,count))

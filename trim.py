import re,sys
P=sys.argv[1];L=[l.split('|') for l in open('/tmp/%s.log'%P) if l[0].isdigit()];t=[float(x) for x in re.findall(r'-?[\d.]+',open('src/trim_%s.hpp'%P).read().split('={')[1])];t+=[0]*(len(L)-len(t))
open('src/trim_%s.hpp'%P,'w').write('static const float TRIM[]={'+','.join('%.1ff'%max(-12,min(11,t[i]-18-float(l[1]))) for i,l in enumerate(L))+'};\n')

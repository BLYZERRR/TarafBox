import re,sys
L=[l.split('|') for l in open('/tmp/r3.log') if l[0].isdigit()];t=[float(x) for x in re.findall(r'-?[\d.]+',open('src/trim.hpp').read().split('={')[1])]
open('src/trim.hpp','w').write('static const float TRIM[]={'+','.join('%.1ff'%max(-12,min(9,t[i]-17-float(l[1]))) for i,l in enumerate(L))+'};\n')

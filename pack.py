import io,sys,re,os
import numpy as np
from PIL import Image
P=sys.argv[1];VO='Rack' in P;RZ='Fiore' in P;NA=0 if VO else 5 if RZ else 10
O='/home/claude/gfx/out_'+('girasole' if RZ else 'herta')+'/';OC='/home/claude/gfx/out/'
S=[('rack','stanzar')] if VO else [('pedali','stanzap')]+[('ampli%d'%i,'stanza%d'%i) for i in range(NA)]+[('cassa%d'%i,k) for i,k in enumerate(['stanzac1','stanzac','stanzac4','stanzacb','stanzacm','stanzaca'])]
sp=dict(mic=(300,230),mic1=(300,230),mic2=(300,230),mic3=(300,230),knobA=(110,110),knobB=(84,84),foot=(90,90),foot1=(90,90),tog0=(60,90),tog1=(60,90),btn=(240,120),btn1=(240,120),logo=(260,96));sp.update({'sel%d'%i:(110,110) for i in range(13)})
if VO:
    for k in('mic','mic1','mic2','mic3','foot','foot1','tog0','tog1'):sp.pop(k)
blob=b'';names=[];h=''
for n,f in S+[(k,k) for k in sp]:
    sc=(n,f) in S;q=O+f+'.png'
    if not os.path.exists(q):
        q=OC+f+'.png' if not sc else None
        if sc:
            alt={'stanza':'stanza0','stanzac':'stanzac'}['stanzac' if f.startswith('stanzac') else 'stanza'];q=O+alt+'.png'
            if not os.path.exists(q):q='/home/claude/gfx/out_girasole/'+alt+'.png'
            print('MANCA',f)
    if f.startswith('mic') and os.path.exists('/home/claude/gfx/out_herta/'+f+'.png'):q='/home/claude/gfx/out_herta/'+f+'.png'
    im=Image.open(q);b=io.BytesIO()
    if sc:
        w,hh=1200,600;im.convert('RGB').resize((2400,1200),Image.LANCZOS).save(b,'JPEG',quality=89,subsampling=0)
    else:
        w,hh=sp[n]
        if n!='logo':
            a=np.array(im.convert('RGBA')).astype(float);H,W=a.shape[:2];y,x=np.mgrid[0:H,0:W];d=np.minimum(np.minimum(x,W-1-x)/W,np.minimum(y,H-1-y)/H);f_=np.clip(d/.13,0,1);f_=f_*f_*(3-2*f_);solid=a[...,3]>235;a[...,3]=np.where(solid,a[...,3],a[...,3]*f_);im=Image.fromarray(a.astype('uint8'),'RGBA')
        im.resize((w*2,hh*2),Image.LANCZOS).save(b,'PNG',optimize=True)
    d=b.getvalue();names.append(n);h+='{%d,%d,%d,%d},'%(len(blob),len(d),w,hh);blob+=d
open('src/gfx_%s.hpp'%P,'w').write('#pragma once\nenum{'+','.join('G_'+n.upper() for n in names)+',GFX_N};\nstruct GfxE{int off,size,w,h;};static const GfxE GFX[]={'+h+'};\n');open('src/gfx_%s.bin'%P,'wb').write(blob);print(P,len(blob)/1e6)

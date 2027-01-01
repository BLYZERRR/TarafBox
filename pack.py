import os,io,sys
P=sys.argv[1];VO='Rack' in P;NA=0 if VO else 5 if P=='Fiore' else 10
from PIL import Image
O='/home/claude/gfx/out_'+('girasole' if 'Fiore' in P else 'herta')+'/';OC='/home/claude/gfx/out/'
BG=['top']+(['rack'] if VO else ['pedali','cassa'])+['ampli%d'%i for i in range(NA)]
names=['top']+['ampli%d'%i for i in range(NA)]+(['rack'] if VO else ['pedali','cassa','mic'])+['knobA','knobB','foot','foot1','tog0','tog1','btn','btn1']+['sel%d'%i for i in range(13)]
sz=dict(top=(1200,170),ampli=(1200,590),pedali=(1200,590),cassa=(1200,590),rack=(1200,590),mic=(300,230),knobA=(110,110),knobB=(84,84),foot=(90,90),foot1=(90,90),tog0=(60,90),tog1=(60,90),btn=(240,120),btn1=(240,120));sz.update({'ampli%d'%i:(1200,590) for i in range(10)})
en=dict(top='G_TOP',ampli='G_AMPLI')
blob=b'';h='#pragma once\nenum{'+','.join('G_'+n.upper() for n in names)+',GFX_N};\nstruct GfxE{int off,size,w,h;};static const GfxE GFX[]={'
for n in names:
    im=Image.open((O+n if os.path.exists(O+n+'.png') else OC+n if n not in BG else O+'ampli0')+'.png');b=io.BytesIO();w,hh=sz.get(n,(110,110))
    if n not in BG:
        import numpy as np
        a=np.array(im.convert('RGBA')).astype(float);H,W=a.shape[:2];y,x=np.mgrid[0:H,0:W];d=np.minimum(np.minimum(x,W-1-x)/W,np.minimum(y,H-1-y)/H);f=np.clip(d/.13,0,1);f=f*f*(3-2*f);solid=a[...,3]>235;a[...,3]=np.where(solid,a[...,3],a[...,3]*f);im=Image.fromarray(a.astype('uint8'),'RGBA')
    if im.mode=='RGBA' and n not in BG:im.resize((w*2,hh*2) if 'sel' not in n or 1 else im.size,Image.LANCZOS).save(b,'PNG',optimize=True)
    else:im.convert('RGB').save(b,'JPEG',quality=91,subsampling=0)
    d=b.getvalue();h+='{%d,%d,%d,%d},'%(len(blob),len(d),w,hh);blob+=d
open('src/gfx_%s.hpp'%P+'','w').write(h+'};\n');open('src/gfx_%s.bin'%P+'','wb').write(blob);print(len(blob)/1e6)

import os,io,sys
from PIL import Image
O='/home/claude/gfx/out/'
names=['top','ampli0','ampli1','ampli2','ampli3','ampli4','pedali','cassa','mic','knobA','knobB','foot','foot1','tog0','tog1','btn','btn1']+['sel%d'%i for i in range(13)]
sz=dict(top=(1200,170),ampli=(1200,590),pedali=(1200,590),cassa=(1200,590),mic=(300,230),ampli0=(1200,590),ampli1=(1200,590),ampli2=(1200,590),ampli3=(1200,590),ampli4=(1200,590),knobA=(110,110),knobB=(84,84),foot=(90,90),foot1=(90,90),tog0=(60,90),tog1=(60,90),btn=(240,120),btn1=(240,120),round0=(180,180),round1=(180,180))
en=dict(top='G_TOP',ampli='G_AMPLI')
blob=b'';h='#pragma once\nenum{'+','.join('G_'+n.upper() for n in names)+',GFX_N};\nstruct GfxE{int off,size,w,h;};static const GfxE GFX[]={'
for n in names:
    im=Image.open(O+(n if os.path.exists(O+n+'.png') else 'ampli0')+'.png');b=io.BytesIO();w,hh=sz.get(n,(110,110))
    if n not in('top','ampli0','ampli1','ampli2','ampli3','ampli4','pedali','cassa'):
        import numpy as np
        a=np.array(im.convert('RGBA')).astype(float);H,W=a.shape[:2];y,x=np.mgrid[0:H,0:W];d=np.minimum(np.minimum(x,W-1-x)/W,np.minimum(y,H-1-y)/H);f=np.clip(d/.13,0,1);f=f*f*(3-2*f);solid=a[...,3]>235;a[...,3]=np.where(solid,a[...,3],a[...,3]*f);im=Image.fromarray(a.astype('uint8'),'RGBA')
    if im.mode=='RGBA' and n not in('top','ampli0','ampli1','ampli2','ampli3','ampli4','pedali','cassa'):im.resize((w*2,hh*2) if 'sel' not in n or 1 else im.size,Image.LANCZOS).save(b,'PNG',optimize=True)
    else:im.convert('RGB').save(b,'JPEG',quality=91,subsampling=0)
    d=b.getvalue();h+='{%d,%d,%d,%d},'%(len(blob),len(d),w,hh);blob+=d
open('src/gfx.hpp','w').write(h+'};\n');open('src/gfx.bin','wb').write(blob);print(len(blob)/1e6)
from fontTools import subset
from fontTools.ttLib import TTFont
F='/usr/share/fonts/truetype/google-fonts/ofl/';out='#pragma once\n'
for n,p in (('fontBold',F+'archivoblack/ArchivoBlack-Regular.ttf'),('fontText',F+'firasans/FiraSans-Medium.ttf'),('fontLcd','/tmp/VT323-Regular.ttf'),('fontBig','/tmp/Jersey10-Regular.ttf')):
    o=subset.Options();o.layout_features=[];f=subset.load_font(p,o);s=subset.Subsetter(o);s.populate(text=''.join(map(chr,range(32,0x17f)))+'ȚțȘș–—’•°…');s.subset(f);f.save('/tmp/x.ttf');out+='static const unsigned char %s[]={%s};\n'%(n,','.join(map(str,open('/tmp/x.ttf','rb').read())))
open('src/fonts.hpp','w').write(out)

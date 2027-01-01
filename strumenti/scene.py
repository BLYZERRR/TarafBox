import bpy,sys,math,random
from mathutils import Vector
import os
PROD=os.environ.get('PROD','herta');GIR=PROD=='girasole';BR='FIORE' if GIR else 'Herta'
arg=sys.argv[1];VAR=int(arg[5:]) if arg.startswith('ampli') and arg[5:].isdigit() else 1;hero=arg.startswith('hero');which='ampli' if hero or arg.startswith('ampli') else arg;SP=int(sys.argv[2]) if len(sys.argv)>2 else 48;Q=float(sys.argv[3]) if len(sys.argv)>3 else 2
bpy.ops.wm.read_factory_settings(use_empty=True);sc=bpy.context.scene
W,H={'top':(1200,170),'icona':(256,256),'lato':(164,314)}.get(which,(1200,590))
SPR=dict(knobA=(110,110),knobB=(84,84),foot=(90,90),foot1=(90,90),tog0=(60,90),tog1=(60,90),btn=(240,120),btn1=(240,120),round0=(180,180),round1=(180,180),mic=(300,230))
if which in SPR:W,H=SPR[which]
if which.startswith('sel'):W,H=110,110
px=lambda x,y:((x-W/2)/100,(H/2-y)/100)
def mat(n,col,rough=.5,metal=0,**k):
    m=bpy.data.materials.new(n);m.use_nodes=True;t=m.node_tree;b=t.nodes['Principled BSDF'];b.inputs['Base Color'].default_value=(*col,1);b.inputs['Roughness'].default_value=rough;b.inputs['Metallic'].default_value=metal
    for a,v in k.items():b.inputs[a.replace('_',' ')].default_value=v
    return m,t,b
def N(t,ty,**k):
    n=t.nodes.new(ty)
    for a,v in k.items():
        if a in n.inputs.keys():n.inputs[a].default_value=v
        else:setattr(n,a,v)
    return n
def coord(t,scale):
    c=N(t,'ShaderNodeTexCoord');m=N(t,'ShaderNodeMapping');m.inputs['Scale'].default_value=scale;t.links.new(c.outputs['Object'],m.inputs[0]);return m.outputs[0]
def bump(t,b,h,s,d=.02):
    n=N(t,'ShaderNodeBump',Strength=s,Distance=d);t.links.new(h,n.inputs['Height']);t.links.new(n.outputs[0],b.inputs['Normal'])
def ramp(t,f,stops):
    r=N(t,'ShaderNodeValToRGB');e=r.color_ramp.elements
    while len(e)<len(stops):e.new(.5)
    for i,(p,c) in enumerate(stops):e[i].position=p;e[i].color=(*c,1)
    t.links.new(f,r.inputs[0]);return r.outputs[0]
def brushed(n,col,rough=.32,ax=0):
    m,t,b=mat(n,col,rough,1);s=(.6,90,90) if ax==0 else (90,.6,90);x=N(t,'ShaderNodeTexNoise',Scale=3.0,Detail=6.0);t.links.new(coord(t,s),x.inputs['Vector'])
    r=N(t,'ShaderNodeMapRange');r.inputs['To Min'].default_value=rough-.1;r.inputs['To Max'].default_value=rough+.16;t.links.new(x.outputs[0],r.inputs[0]);t.links.new(r.outputs[0],b.inputs['Roughness']);bump(t,b,x.outputs[0],.12,.01);return m
def wood(n,dark=1.):
    m,t,b=mat(n,(.2,.08,.03),.32,0,Coat_Weight=.55,Coat_Roughness=.12);v=coord(t,(.35,3.2,3.2));no=N(t,'ShaderNodeTexNoise',Scale=2.2,Detail=9.0,Roughness=.62,Distortion=1.1);t.links.new(v,no.inputs['Vector'])
    f=N(t,'ShaderNodeTexNoise',Scale=9.0,Detail=4.0);t.links.new(coord(t,(.5,22,22)),f.inputs['Vector']);mx=N(t,'ShaderNodeMath',operation='MULTIPLY_ADD');t.links.new(f.outputs[0],mx.inputs[0]);mx.inputs[1].default_value=.35;t.links.new(no.outputs[0],mx.inputs[2])
    c=ramp(t,mx.outputs[0],[(.42,(.030*dark,.011*dark,.005*dark)),(.6,(.13*dark,.048*dark,.018*dark)),(.72,(.26*dark,.105*dark,.04*dark)),(.88,(.10*dark,.035*dark,.013*dark))]);t.links.new(c,b.inputs['Base Color']);bump(t,b,f.outputs[0],.12,.01);return m
def leather(n,col):
    m,t,b=mat(n,col,.55);v=N(t,'ShaderNodeTexVoronoi',Scale=26.0);t.links.new(coord(t,(1,1,1)),v.inputs['Vector']);bump(t,b,v.outputs[0],.55,.025);return m
def paint(n,col):
    m,t,b=mat(n,col,.34,.35,Coat_Weight=.8,Coat_Roughness=.08);x=N(t,'ShaderNodeTexNoise',Scale=160.0,Detail=2.0);t.links.new(coord(t,(1,1,1)),x.inputs['Vector']);bump(t,b,x.outputs[0],.07,.006);return m
def black(n='blk',r=.4,c=.012):
    m,t,b=mat(n,(c,c,c*1.05),r,0);x=N(t,'ShaderNodeTexNoise',Scale=120.0,Detail=3.0);t.links.new(coord(t,(1,1,1)),x.inputs['Vector']);bump(t,b,x.outputs[0],.1,.008);return m
def emi(n,col,s):
    m=bpy.data.materials.new(n);m.use_nodes=True;t=m.node_tree;b=t.nodes['Principled BSDF'];b.inputs['Base Color'].default_value=(0,0,0,1);b.inputs['Emission Color'].default_value=(*col,1);b.inputs['Emission Strength'].default_value=s;return m
chrome=mat('chr',(.82,.82,.84),.09,1)[0];steel=brushed('steel',(.55,.55,.57),.28);screwm=mat('scr',(.45,.43,.4),.25,1)[0]
def box(x0,y0,x1,y1,z,h,m,bev=.04,seg=4):
    a,b=px(x0,y0);c,d=px(x1,y1);bpy.ops.mesh.primitive_cube_add(size=1,location=((a+c)/2,(b+d)/2,z+h/2));o=bpy.context.object;o.scale=(abs(c-a),abs(b-d),h);bpy.ops.object.transform_apply(location=False,scale=True)
    if bev:q=o.modifiers.new('b','BEVEL');q.width=bev;q.segments=seg;q.limit_method='ANGLE';bpy.ops.object.shade_smooth()
    o.data.materials.append(m);return o
def cyl(x,y,r,z,h,m,bev=.02,v=96,loc=None):
    a,b=loc or px(x,y);bpy.ops.mesh.primitive_cylinder_add(vertices=v,radius=r/100,depth=h,location=(a,b,z+h/2));o=bpy.context.object
    if bev:q=o.modifiers.new('b','BEVEL');q.width=bev;q.segments=4;q.limit_method='ANGLE'
    bpy.ops.object.shade_smooth()
    if bev:o.modifiers.new('w','WEIGHTED_NORMAL')
    o.data.materials.append(m);return o
def cut(o,x0,y0,x1,y1,bev=.05):
    z=o.location.z;c=box(x0,y0,x1,y1,z-3,6,chrome,0)
    if bev:
        q=c.modifiers.new('b','BEVEL');q.width=bev;q.segments=6;q.limit_method='NONE';
    m=o.modifiers.new('c','BOOLEAN');m.object=c;m.solver='EXACT';o.modifiers.move(len(o.modifiers)-1,0);c.hide_render=True;c.display_type='WIRE'
def screw(x,y,z,r=6.5):
    cyl(x,y,r,z,.05,screwm,.018,48);a=random.random()*3
    p=px(x,y);bpy.ops.mesh.primitive_cube_add(size=1,location=(p[0],p[1],z+.05));o=bpy.context.object;o.scale=(r*1.5/100,.016,.012);o.rotation_euler[2]=a;o.data.materials.append(black('sl',.8,.003))
def light(x,y,z,sx,sy,e,col=(1,1,1),tgt=(0,0,0)):
    l=bpy.data.lights.new('l','AREA');l.shape='RECTANGLE';l.size=sx;l.size_y=sy;l.energy=e;l.color=col;o=bpy.data.objects.new('l',l);sc.collection.objects.link(o);o.location=(x,y,z);o.rotation_euler=(Vector(tgt)-Vector((x,y,z))).to_track_quat('-Z','Y').to_euler();return o
def text(s,x,y,z,size,m,font,ext=.02,al='CENTER'):
    c=bpy.data.curves.new('t','FONT');c.body=s;c.size=size;c.extrude=ext;c.bevel_depth=.006;c.align_x=al;c.align_y='CENTER';c.font=bpy.data.fonts.load(font);c.space_character=1.12 if s=='FIORE' else 1;o=bpy.data.objects.new('t',c);sc.collection.objects.link(o);a,b=px(x,y);o.location=(a,b,z);c.materials.append(m);return o
def logo():
    m,t,b=mat('logo',(.85,.62,.30),.2,1);b.inputs['Emission Color'].default_value=(.9,.58,.24,1);b.inputs['Emission Strength'].default_value=.42;return m
GF='/usr/share/fonts/truetype/google-fonts/'
LFONT='/home/claude/gfx/'+('PlayfairDisplaySC-Regular.ttf' if GIR else 'Lobster-Regular.ttf')
def pointer_knob(kind,ang=0):
    if kind=='A':
        cyl(W/2,H/2,34,0,.10,brushed('sk',(.62,.62,.64),.22),.03);k=mat('kb',(.010,.010,.011),.28,0,Coat_Weight=.4)[0];bod=cyl(W/2,H/2,28,.10,.34,k,.05)
        for i in range(36):
            a=i*math.pi/18;bpy.ops.mesh.primitive_cylinder_add(vertices=12,radius=.021,depth=.28,location=(.285*math.cos(a),.285*math.sin(a),.25));o=bpy.context.object;bpy.ops.object.shade_smooth();o.data.materials.append(k)
        cyl(W/2,H/2,20,.44,.02,brushed('cap',(.7,.7,.72),.2),.008)
    elif kind=='B':
        k=mat('kb2',(.62,.56,.44),.3,0,Coat_Weight=.6)[0];cyl(W/2,H/2,24,0,.12,k,.05);cyl(W/2,H/2,19,.12,.24,k,.05)
        for i in range(24):
            a=i*math.pi/12;bpy.ops.mesh.primitive_cylinder_add(vertices=12,radius=.02,depth=.2,location=(.19*math.cos(a),.19*math.sin(a),.22));o=bpy.context.object;bpy.ops.object.shade_smooth();o.data.materials.append(k)
    else:
        k=mat('kc',(.012,.012,.013),.25,0,Coat_Weight=.7)[0];g=[];g.append(cyl(W/2,H/2,27,0,.10,k,.035))
        v=[(-.17,-.30),(.17,-.30),(.13,.12),(.03,.42),(-.03,.42),(-.13,.12)];me=bpy.data.meshes.new('c');n=len(v);me.from_pydata([(x,y,.08) for x,y in v]+[(x*.72,y*.96,.44) for x,y in v],[],[tuple(range(n))[::-1],tuple(range(n,2*n))]+[(i,(i+1)%n,n+(i+1)%n,n+i) for i in range(n)]);o=bpy.data.objects.new('c',me);sc.collection.objects.link(o);me.materials.append(k);q=o.modifiers.new('b','BEVEL');q.width=.035;q.segments=4
        bpy.ops.mesh.primitive_cube_add(size=1,location=(0,.24,.445));l=bpy.context.object;l.scale=(.028,.30,.012);l.data.materials.append(emi('w',(1,.95,.85),.9));e=bpy.data.objects.new('p',None);sc.collection.objects.link(e)
        for z in (o,l):z.parent=e
        e.rotation_euler[2]=-ang
def brass_():return bpy.data.materials.get('ott') or brushed('ott',(.83,.60,.27),.22)
def prism(pts,x,y,z,h,m,rot=0,bev=.02):
    me=bpy.data.meshes.new('pr');n=len(pts);me.from_pydata([(a,b,0) for a,b in pts]+[(a,b,h) for a,b in pts],[],[tuple(range(n))[::-1],tuple(range(n,2*n))]+[(i,(i+1)%n,n+(i+1)%n,n+i) for i in range(n)]);o=bpy.data.objects.new('pr',me);sc.collection.objects.link(o);a,b=px(x,y);o.location=(a,b,z);o.rotation_euler[2]=rot;me.materials.append(m);q=o.modifiers.new('b','BEVEL');q.width=bev;q.segments=3;return o
def star(x,y,r,z,rot=0,top=None):
    r/=100;prism([((r if k%2==0 else r*.45)*math.sin(k*math.pi/5),(r if k%2==0 else r*.45)*math.cos(k*math.pi/5)) for k in range(10)],x,y,z,.05,brass_(),rot,.016)
    if top is not None:thread(x,top,y-r*80,z+.02)
def thread(x,y0,y1,z):
    a,b=px(x,(y0+y1)/2);bpy.ops.mesh.primitive_cylinder_add(vertices=10,radius=.0055,depth=abs(y1-y0)/100,location=(a,b,z),rotation=(math.pi/2,0,0));bpy.context.object.data.materials.append(brass_())
def moon(x,y,r,z,top=None):
    r/=100;P=[(r*math.cos(t),r*math.sin(t)) for t in [math.radians(55+250*i/40) for i in range(41)]];x0,y0=P[-1];x1,y1=P[0];c=r*.42;R2=math.hypot(x0-c,y0);a0=math.atan2(y0,x0-c)%(2*math.pi);a1=math.atan2(y1,x1-c)%(2*math.pi);P+=[(c+R2*math.cos(a0+(a1-a0)*i/30),R2*math.sin(a0+(a1-a0)*i/30)) for i in range(1,30)]
    prism(P,x,y,z,.06,brass_(),-.35,.02)
    if top is not None:thread(x-3,top,y-r*92,z+.02)
def ivy(path,z,seed,dens=14,size=18):
    """ramo con foglie lungo una spezzata in pixel"""
    random.seed(seed);P=[];
    for (x0,y0),(x1,y1) in zip(path,path[1:]):
        L=math.hypot(x1-x0,y1-y0);n=max(2,int(L/6))
        for i in range(n):P.append((x0+(x1-x0)*i/n,y0+(y1-y0)*i/n,math.atan2(-(y1-y0),x1-x0)))
    cu=bpy.data.curves.new('iv','CURVE');cu.dimensions='3D';cu.bevel_depth=.020;cu.bevel_resolution=4;sp=cu.splines.new('POLY');sp.points.add(len(P)-1);pp=[]
    for i,(x,y,a) in enumerate(P):
        w=math.sin(i*.33+seed)*6+math.sin(i*.13)*4;X=x-math.sin(-a)*w*0+ (w if abs(math.sin(a))>.5 else 0);Y=y+(w if abs(math.sin(a))<=.5 else 0);q=px(X,Y);sp.points[i].co=(*q,z+.02+.012*math.sin(i*.5),1);pp.append((X,Y,a))
    o=bpy.data.objects.new('iv',cu);sc.collection.objects.link(o);cu.materials.append(mat('ramo',(.09,.045,.018),.7)[0]);ms=[mat('fo%d'%k,c,.42,0,Coat_Weight=.3)[0] for k,c in enumerate(((.035,.115,.022),(.060,.165,.030),(.025,.080,.020),(.14,.17,.030)))]
    S=[(0,0),(.20,.34),(.52,.40),(.46,.20),(.78,.24),(1.05,0),(.78,-.24),(.46,-.20),(.52,-.40),(.20,-.34)]
    for k in range(int(len(pp)*6/dens)):
        i=min(len(pp)-1,int(k*dens/6));X,Y,a=pp[i];sd=1 if k%2 else -1;r=size*random.uniform(.7,1.25)/100;me=bpy.data.meshes.new('fg');vs=[(0.45*r,0,.055*r+.02)]+[(u*r,v*r,(-.10*abs(v)-.16*u*u)*r+.02) for u,v in S];n=len(S);me.from_pydata(vs,[],[(0,1+j,1+(j+1)%n) for j in range(n)]);o=bpy.data.objects.new('fg',me);sc.collection.objects.link(o);o.location=(*px(X,Y),z+.05);o.rotation_euler=(random.uniform(-.25,.25),random.uniform(-.35,-.05),a+sd*random.uniform(.6,1.4));me.materials.append(random.choice(ms));q=o.modifiers.new('s','SUBSURF');q.levels=q.render_levels=1;q=o.modifiers.new('t','SOLIDIFY');q.thickness=.008
        for p in me.polygons:p.use_smooth=True
def razi():
    m,t,b=mat('razi',(.90,.86,.76),.22,.15,Coat_Weight=1.,Coat_Roughness=.04);b.inputs['Emission Color'].default_value=(1,.90,.74,1);b.inputs['Emission Strength'].default_value=.55;return m
def sunflower(x,y,R,z,tilt=(0,0,0)):
    """girasole originale: due corone di petali e disco a fillotassi"""
    random.seed(7);root=bpy.data.objects.new('sf',None);sc.collection.objects.link(root);a,b=px(x,y);root.location=(a,b,z);root.rotation_euler=tilt;R=R/100
    pm,t,bs=mat('pet',(.95,.50,.01),.42,0,Coat_Weight=.25,Coat_Roughness=.3);tc=N(t,'ShaderNodeTexCoord');sp=N(t,'ShaderNodeSeparateXYZ');t.links.new(tc.outputs['UV'],sp.inputs[0]);c=ramp(t,sp.outputs[0],[(0,(.55,.13,.004)),(.30,(.93,.38,.006)),(1,(1,.66,.03))]);t.links.new(c,bs.inputs['Base Color'])
    w=N(t,'ShaderNodeTexWave',Scale=5.0,Distortion=1.0);w.bands_direction='Y';t.links.new(tc.outputs['UV'],w.inputs['Vector']);bump(t,bs,w.outputs[0],.35,.01)
    def petal(ang,L,Wd,lift,z0,tw):
        n,m=16,9;vs=[];fs=[];uv=[]
        for i in range(n+1):
            u=i/n;r=R*.40+L*u;wd=Wd*(math.sin(math.pi*min(1,u*.93+.07)**.85)**.8+.02);h=z0+lift*math.sin(u*2.1)*L-.25*L*u*u
            for j in range(m):
                q=j/(m-1)*2-1;yy=q*wd*.5;zz=h-.35*wd*q*q*(.6)+.05*wd*math.cos(q*9)+tw*q*wd*u;vs.append((r,yy,zz));uv.append((u,q*.5+.5))
        for i in range(n):
            for j in range(m-1):fs.append((i*m+j,(i+1)*m+j,(i+1)*m+j+1,i*m+j+1))
        me=bpy.data.meshes.new('pt');me.from_pydata(vs,[],fs);ul=me.uv_layers.new()
        for p in me.polygons:
            p.use_smooth=True
            for li in p.loop_indices:ul.data[li].uv=uv[me.loops[li].vertex_index]
        o=bpy.data.objects.new('pt',me);sc.collection.objects.link(o);o.parent=root;o.rotation_euler[2]=ang;me.materials.append(pm);q=o.modifiers.new('s','SOLIDIFY');q.thickness=.006
    for k,(cnt,sc_,zz,lf) in enumerate(((21,1.,.02,.16),(21,.93,.06,.30),(16,.80,.10,.45))):
        for i in range(cnt):petal(2*math.pi*(i+.5*k+random.uniform(-.16,.16))/cnt,R*.62*sc_*random.uniform(.90,1.06),R*.235*random.uniform(.9,1.1),lf*random.uniform(.7,1.2),zz*R*1.4,random.uniform(-.3,.3))
    bpy.ops.mesh.primitive_uv_sphere_add(radius=1,segments=64,ring_count=24);o=bpy.context.object;o.scale=(R*.45,R*.45,R*.15);o.parent=root;o.location=(0,0,.05*R);bpy.ops.object.shade_smooth();o.data.materials.append(mat('dk',(.035,.014,.005),.8)[0])
    sd=[mat('sd%d'%i,c,.55)[0] for i,c in enumerate(((.10,.045,.010),(.050,.018,.006),(.13,.05,.010),(.48,.20,.012)))]
    bpy.ops.mesh.primitive_uv_sphere_add(radius=1,segments=12,ring_count=8);bs_=bpy.context.object;bpy.ops.object.shade_smooth();bs_.hide_render=True;ms=[]
    for m in sd:
        q=bs_.data.copy();q.materials.clear();q.materials.append(m);ms.append(q)
    M=420
    for i in range(M):
        f=(i+.5)/M;r=R*.455*math.sqrt(f);an=i*2.399963;h=R*.15*math.sqrt(max(0,1-(r/(R*.47))**2))+.05*R;k=3 if f>.80 else 2 if f>.55 else 1 if f>.16 else 0;o=bpy.data.objects.new('sd',ms[k]);sc.collection.objects.link(o);o.parent=root;o.location=(r*math.cos(an),r*math.sin(an),h);s_=R*(.0125+.010*f);o.scale=(s_*1.25,s_*.8,s_*(2.2 if k==3 else 1.5));o.rotation_euler[2]=an

def cloth(n,ca,cb,fleck=None,cell=4.6):
    """tela intrecciata vera: trama e ordito alternati, fili irregolari"""
    m,t,b=mat(n,ca,.88);v=coord(t,(1,1,1));sx=N(t,'ShaderNodeSeparateXYZ');t.links.new(v,sx.inputs[0]);p=cell/100
    def ma(op,a,c=None,d=None):
        q=N(t,'ShaderNodeMath',operation=op)
        for i,z in enumerate((a,c,d)):
            if z is None:continue
            if isinstance(z,(int,float)):q.inputs[i].default_value=z
            else:t.links.new(z,q.inputs[i])
        return q.outputs[0]
    no=N(t,'ShaderNodeTexNoise',Scale=6.0,Detail=3.0);t.links.new(v,no.inputs['Vector']);wob=ma('MULTIPLY',ma('SUBTRACT',no.outputs[0],.5),.045)
    X=ma('ADD',sx.outputs[0],wob);Y=ma('ADD',sx.outputs[1],wob)
    hx=ma('ABSOLUTE',ma('SINE',ma('MULTIPLY',X,math.pi/p)));hy=ma('ABSOLUTE',ma('SINE',ma('MULTIPLY',Y,math.pi/p)))
    ck=ma('FLOORED_MODULO',ma('ADD',ma('FLOOR',ma('DIVIDE',X,p)),ma('FLOOR',ma('DIVIDE',Y,p))),2.)
    h=ma('ADD',ma('MULTIPLY',ma('POWER',ma('MULTIPLY',hx,ma('ADD',ma('MULTIPLY',hy,.35),.65)),.6),ck),ma('MULTIPLY',ma('POWER',ma('MULTIPLY',hy,ma('ADD',ma('MULTIPLY',hx,.35),.65)),.6),ma('SUBTRACT',1.,ck)))
    fn=N(t,'ShaderNodeTexNoise',Scale=34.0,Detail=5.0);t.links.new(v,fn.inputs['Vector'])
    mx=N(t,'ShaderNodeMix');mx.data_type='RGBA';mx.inputs[6].default_value=(*ca,1);mx.inputs[7].default_value=(*cb,1);t.links.new(ck,mx.inputs[0]);col=mx.outputs[2]
    if fleck:
        # filo metallico ogni 5
        k=ma('LESS_THAN',ma('FLOORED_MODULO',ma('FLOOR',ma('DIVIDE',X,p)),5.),.5);k=ma('MULTIPLY',k,ck);m2=N(t,'ShaderNodeMix');m2.data_type='RGBA';t.links.new(k,m2.inputs[0]);t.links.new(col,m2.inputs[6]);m2.inputs[7].default_value=(*fleck,1);col=m2.outputs[2]
    sh=ma('MULTIPLY',ma('ADD',ma('MULTIPLY',h,.85),.15),ma('ADD',ma('MULTIPLY',fn.outputs[0],1.1),1.15));m3=N(t,'ShaderNodeMix');m3.data_type='RGBA';m3.blend_type='MULTIPLY';m3.inputs[0].default_value=1;t.links.new(col,m3.inputs[6]);t.links.new(sh,m3.inputs[7]);t.links.new(m3.outputs[2],b.inputs['Base Color']);bump(t,b,h,.8,.03);return m
def tolex(n,col,rough=.5):
    m,t,b=mat(n,col,rough);v=coord(t,(1,1,1));a=N(t,'ShaderNodeTexVoronoi',Scale=34.0);a.feature='DISTANCE_TO_EDGE';no=N(t,'ShaderNodeTexNoise',Scale=9.0,Detail=6.0,Distortion=.8);t.links.new(v,no.inputs['Vector']);ad=N(t,'ShaderNodeVectorMath',operation='ADD');sc_=N(t,'ShaderNodeVectorMath',operation='SCALE');t.links.new(no.outputs[1],sc_.inputs[0]);sc_.inputs['Scale'].default_value=.10;t.links.new(v,ad.inputs[0]);t.links.new(sc_.outputs[0],ad.inputs[1]);t.links.new(ad.outputs[0],a.inputs['Vector'])
    r=N(t,'ShaderNodeMapRange');r.inputs['From Max'].default_value=.16;t.links.new(a.outputs[0],r.inputs[0]);bump(t,b,r.outputs[0],.42,.014);c=ramp(t,r.outputs[0],[(0,tuple(x*.62 for x in col)),(.6,col)]);t.links.new(c,b.inputs['Base Color']);rr=N(t,'ShaderNodeMapRange');rr.inputs['To Min'].default_value=rough+.18;rr.inputs['To Max'].default_value=rough-.06;t.links.new(no.outputs[0],rr.inputs[0]);t.links.new(rr.outputs[0],b.inputs['Roughness']);return m
def pipe(x0,y0,x1,y1,r,z,th,m):
    """cordoncino arrotondato"""
    cu=bpy.data.curves.new('pi','CURVE');cu.dimensions='3D';cu.bevel_depth=th/100;cu.bevel_resolution=6;sp=cu.splines.new('POLY');P=[]
    for cx,cy,a0 in((x1-r,y0+r,90),(x0+r,y0+r,180),(x0+r,y1-r,270),(x1-r,y1-r,0)):
        for k in range(13):
            a=math.radians(a0+90*k/12 if a0!=90 else 90+0*k);a=math.radians({90:0,180:90,270:180,0:270}[a0]+90*k/12);q=px(cx,cy);P.append((q[0]+r/100*math.cos(a),q[1]+r/100*math.sin(a)))
    sp.points.add(len(P)-1)
    for i,(a,b) in enumerate(P):sp.points[i].co=(a,b,z,1)
    sp.use_cyclic_u=True;o=bpy.data.objects.new('pi',cu);sc.collection.objects.link(o);cu.materials.append(m)
SK=[ # pelle, tela a/b, filo, cordoncino, pannello, targhetta scura?
 ((.52,.42,.27),(.16,.022,.022),(.085,.012,.014),None,(.75,.68,.52),(.075,.072,.070)),
 ((.62,.58,.50),(.42,.34,.22),(.24,.18,.11),(.55,.40,.16),(.10,.08,.06),(.52,.53,.54)),
 ((.020,.060,.062),(.30,.25,.17),(.15,.12,.08),(.50,.36,.14),(.75,.68,.52),(.66,.56,.38)),
 ((.17,.075,.030),(.36,.29,.19),(.20,.15,.095),None,(.70,.62,.46),(.66,.54,.34)),
 ((.014,.026,.060),(.26,.27,.28),(.12,.125,.13),(.55,.55,.56),(.72,.72,.70),(.52,.53,.54)),
 ((.016,.015,.015),(.060,.056,.050),(.030,.028,.026),(.42,.31,.13),(.62,.48,.22),(.080,.075,.070)),
 ((.075,.072,.068),(.30,.25,.18),(.16,.13,.09),None,(.70,.66,.58),(.60,.52,.38)),
 ((.125,.012,.014),(.34,.27,.17),(.18,.14,.085),(.55,.40,.16),(.75,.68,.52),(.66,.56,.38)),
 ((.040,.016,.060),(.050,.048,.052),(.022,.021,.024),(.38,.36,.40),(.55,.54,.58),(.080,.074,.090)),
 ((.034,.035,.037),(.070,.072,.075),(.030,.031,.033),None,(.46,.46,.48),(.075,.076,.082))]
SG=[((.50,.385,.25),(.40,.315,.205),(.155,.085,.045),None,(.12,.055,.028),(.095,.070,.052)),
 ((.13,.055,.026),(.46,.38,.26),(.26,.19,.115),None,(.66,.55,.38),(.62,.50,.31)),
 ((.60,.55,.46),(.17,.085,.042),(.085,.042,.022),(.55,.38,.13),(.15,.07,.035),(.62,.50,.31)),
 ((.070,.080,.045),(.43,.35,.23),(.23,.175,.105),None,(.66,.55,.38),(.62,.50,.31)),
 ((.022,.017,.014),(.22,.13,.065),(.10,.055,.028),(.55,.38,.13),(.60,.47,.27),(.095,.070,.052))]
def enamel(s_,x,y,z,size,col=(.88,.84,.74)):
    m=mat('sm',col,.28,.0,Coat_Weight=.8,Coat_Roughness=.08)[0];e=mat('bordo',(.80,.62,.36),.32,1)[0]
    o=text(s_,x,y,z,size,e,LFONT,.045);text(s_,x,y,z+.05,size,m,LFONT,.018)
def badge(x,y,big=1.):
    if GIR:enamel('FIORE',x,y,-.34,.62*big)
    else:enamel('Herta',x,y,-.34,.86*big)

random.seed(4)
sprite=which in SPR or which.startswith('sel')
if which=='ampli':
    K=(SG if GIR else SK)[VAR];box(-80,-80,1280,670,-3.2,.1,mat('wall',(.030,.027,.025),.7)[0],0)
    fr=box(22,16,1178,576,-1.7,2.0,tolex('w',K[0]),.20,10);cut(fr,66,54,1134,318,.07);cut(fr,66,336,1134,546,.07)
    pm=mat('cord',K[4],.45)[0];pipe(64,52,1136,320,9,.30,3.4,pm);pipe(64,334,1136,548,9,.30,3.4,pm)
    box(50,40,1150,330,-.62,.06,cloth('tela',K[1],K[2],K[3]),0)
    p=box(70,340,1130,542,-.35,.42,brushed('pan',K[5],.30),.02)
    for x in(86,1114):
        for y in(356,526):screw(x,y,.07,5.5)
    if GIR:sunflower(600,224,72,-.50);badge(600,108,1.)
    else:badge(600,186,1.2)
    light(-4,7,7,8,2.0,820,(1,.96,.90),(0,-.5,0));light(6,3,7,2.4,5,300,(.82,.90,1));light(0,-7,5,9,1.4,240,(1,.88,.74));light(-8,1,2.5,.7,5,90,(1,.96,.9),(0,1,-.5));light(0,0,9,3,3,70,(1,.97,.92))
elif which in('icona','lato'):
    K=(SG if GIR else SK)[0];V=which=='lato';box(-60,-60,W+60,H+60,-.62,.06,cloth('tela',K[1],K[2],K[3],6.4 if not V else 4.6),0)
    if not V:fr=box(-4,-4,W+4,H+4,-.9,1.1,tolex('w',K[0]),.34,10);cut(fr,24,24,W-24,H-24,.07);pipe(23,23,W-23,H-23,14,.16,4,mat('cord',K[4],.45)[0])
    if GIR:
        if V:enamel('FIORE',W/2,72,-.34,.72);sunflower(W/2,172,62,-.5)
        else:sunflower(W/2,H/2,92,-.5)
    else:enamel('Herta' if V else 'H',W/2-(0 if V else 4),H/2-(10 if V else 0),-.34,.80 if V else 2.1)
    light(-2,4,5,4,2.0,260,(1,.96,.90));light(3,1,4,1.5,3,70,(.82,.90,1));light(0,-4,4,5,1.2,60,(1,.88,.74))
elif which=='rack':
    box(-80,-80,1280,670,-3.2,.1,mat('wall',(.030,.027,.025),.7)[0],0)
    K=(SG if GIR else SK)[0];fr=box(6,6,1194,584,-1.7,2.0,tolex('w',K[0]),.20,10);cut(fr,22,48,1178,542,.07);pipe(20,46,1180,544,9,.30,3.4,mat('cord',K[4],.45)[0])
    box(10,40,1190,550,-.9,.1,black('fondo',.6,.01),0)
    for y in(62,528):
        box(14,y-9,1186,y+9,-.62,.16,steel,.02)
    cols=[(.125,.070,.040),(.62,.56,.45),(.115,.100,.080),(.52,.42,.28),(.125,.070,.040),(.115,.100,.080)] if GIR else [(.075,.072,.070),(.60,.57,.50),(.20,.030,.032),(.075,.072,.070),(.035,.075,.085),(.60,.57,.50)]
    for i,c in enumerate(cols):
        cx=115+i*194;box(cx-94,54,cx+94,536,-.46,.34,brushed('mo%d'%i,c,.34,1),.025,3)
        for y in(68,522):
            for sx in(-80,80):screw(cx+sx,y,-.12,5.5)
        box(cx-78,122,cx+78,124.5,-.13,.03,mat('fil%d'%i,(.75,.62,.38),.3,1)[0],0);box(cx-78,388,cx+78,390.5,-.13,.03,bpy.data.materials['fil%d'%i],0)
    light(-4,7,7,8,2.0,760,(1,.96,.90),(0,-.5,0));light(6,3,7,2.4,5,280,(.82,.90,1));light(0,-7,5,9,1.4,240,(1,.88,.74));light(0,0,9,3,3,60,(1,.97,.92))
elif which=='pedali':
    m,t,b=mat('floor',(.02,.018,.016),.5);bb=tolex('wf',(.045,.040,.036),.7);box(-50,-50,1250,640,-1.2,.1,bb,0)
    for i in range(4):
        y=62+i*138;box(8,y,1192,y+96,-.75,.35,black('rail',.5,.012),.05)
        for x in(26,1174):screw(x,y+48,-.40,7)
    cols=[(.55,.49,.38),(.085,.11,.062),(.26,.075,.030),(.085,.125,.16),(.40,.27,.11),(.040,.030,.026)] if GIR else [(.50,.46,.38),(.050,.075,.040),(.15,.016,.018),(.016,.055,.075),(.30,.13,.028),(.030,.029,.034)]
    for i,c in enumerate(cols):
        cx=115+i*194;box(cx-86,85,cx+86,505,-.38,.42,paint('p%d'%i,c),.10,8);box(cx-72,98,cx+72,302,.0,.05,black('pb%d'%i,.35,.014) if i not in(0,) else brushed('pbs',(.6,.58,.54),.3),.02)
        for sx in(-76,76):
            for y in(95+3,495):screw(cx+sx,y,.04,5)
        for s in(-1,1):
            a=px(cx+s*92,150);bpy.ops.mesh.primitive_cylinder_add(radius=.13,depth=.22,location=(a[0],a[1],-.18),rotation=(0,math.pi/2,0));bpy.context.object.data.materials.append(chrome)
        cyl(cx,362,9,.04,.03,chrome,.01)
    light(-3,6,7,7,1.6,430,(1,.96,.9),(0,-1,0));light(6,1,7,1.6,5,130,(.8,.88,1));light(-6,-2,5,1.5,4,60,(1,.75,.5))
elif which=='cassa':
    box(-50,-50,1250,640,-3.2,.1,mat('wall',(.03,.025,.022),.8)[0],0)
    K=(SG if GIR else SK)[0 if GIR else 5];fr=box(22,14,1178,576,-1.7,2.0,tolex('w',K[0]),.20,10);cut(fr,62,50,1138,374,.07);cut(fr,62,392,1138,548,.07);pm=mat('cord',K[4],.45)[0];pipe(60,48,1140,376,9,.30,3.4,pm);pipe(60,390,1140,550,9,.30,3.4,pm)
    box(46,40,1154,384,-.62,.06,cloth('tela',K[1],K[2],K[3]),0);sh=mat('omb',(0,0,0),1)[0]
    box(50,386,1150,552,-.4,.4,brushed('pan',(.045,.045,.05),.38),.02)
    for x in(82,1118):
        for y in(408,530):screw(x,y,.0)
    if GIR:sunflower(870,240,62,-.50);badge(870,138,.86)
    else:badge(870,211,.9)
    light(-3,6,7,7,1.8,700,(1,.95,.88),(0,-1,0));light(6,1,7,1.6,5,130,(.8,.88,1));light(0,-7,6,10,3,200,(1,.88,.75))
elif which in('strumenti','jam'):
    box(-50,-50,1250,640,-2.2,.1,mat('wall',(.03,.025,.022),.8)[0],0);fr=box(22,18,1178,574,-1.4,1.7,wood('w'),.14,8);cut(fr,58,46,1142,546,.12)
    box(50,40,1150,552,-.5,.35,brushed('pan',(.045,.045,.05),.38),.02);bz=brushed('brs',(.62,.45,.24),.24)
    for x in(76,1124):
        for y in(64,528):screw(x,y,-.15)
    if which=='strumenti':box(90,268,1110,272,-.15,.04,bz,.01);text(BR,600,505,-.13,.30,logo(),LFONT,.03)
    else:box(90,280,1110,284,-.15,.04,bz,.01);box(618,300,622,520,-.15,.04,bz,.01);box(248,218,952,262,-.16,.03,black('led',.3,.006),.02)
    light(-3,6,7,7,1.8,700,(1,.95,.88),(0,-1,0));light(6,1,7,1.6,5,120,(.8,.88,1));light(0,-7,6,10,3,260,(1,.88,.75))
elif which=='top':
    p=box(-20,-10,1220,176,-.5,.5,brushed('pan',(.06,.06,.065),.36),.03);cut(p,286,16,854,154,.08);box(270,6,870,164,-.48,.05,black('w',.6,.006),0)
    fr=box(276,8,864,162,-.02,.06,brushed('fr',(.30,.29,.28),.25),.03);cut(fr,288,18,852,152,.07)
    for x in(16,1184):
        for y in(18,152):screw(x,y,.0,8)
    text(BR,76 if GIR else 34,44,.0,.46 if GIR else .62,mat('sm',(.90,.86,.77),.3,0,Coat_Weight=.7)[0],LFONT,.03,'LEFT')
    if GIR:sunflower(44,44,22,.02)
    light(-1,5,6,12,1.4,330,(1,.95,.88));light(1,-4,5,12,1.5,120,(.9,.93,1))
else:
    bpy.ops.mesh.primitive_plane_add(size=20);pl=bpy.context.object;pl.data.materials.append(mat('c',(.2,.2,.2),.8)[0]);pl.is_shadow_catcher=True
    if which=='knobA':pointer_knob('A')
    elif which=='knobB':pointer_knob('B')
    elif which.startswith('sel'):pointer_knob('C',math.radians(-135+22.5*int(which[3:])))
    elif which=='mic':
        gb=mat('gb',(.03,.03,.033),.35,.6)[0];R=math.radians(-38)
        def along(d,r0,r1,ln,m,z=.55):
            bpy.ops.mesh.primitive_cone_add(vertices=64,radius1=r1,radius2=r0,depth=ln,location=(-.62+math.cos(R)*(d+ln/2),.42+math.sin(R)*(d+ln/2),z));o=bpy.context.object;o.rotation_euler=Vector((-math.cos(R),-math.sin(R),0)).to_track_quat('Z','Y').to_euler();q=o.modifiers.new('b','BEVEL');q.width=.02;q.segments=3;q.limit_method='ANGLE';bpy.ops.object.shade_smooth();o.data.materials.append(m);return o
        ms,t,b=mat('msh',(.30,.30,.32),.35,1);ck=N(t,'ShaderNodeTexChecker',Scale=42.0);t.links.new(coord(t,(1,1,1)),ck.inputs['Vector']);bump(t,b,ck.outputs[1],1.0,.02)
        along(0,.15,.165,.30,ms);along(.30,.18,.18,.05,chrome);along(.35,.165,.12,.62,gb);along(.97,.115,.105,.75,gb);along(1.72,.07,.07,.10,chrome)
    elif which.startswith('foot'):
        cyl(45,45,30,0,.08,chrome,.02,6);cyl(45,45,24,.06,.06,steel,.02);cyl(45,45,19,.1,.12 if which=='foot1' else .24,chrome,.07)
    elif which.startswith('tog'):
        cyl(30,45,17,0,.07,chrome,.02,6);cyl(30,45,12.5,.05,.08,screwm,.03);d=1 if which=='tog1' else -1
        dirv=Vector((0,d*.62,.78));bpy.ops.mesh.primitive_cone_add(vertices=48,radius1=.052,radius2=.085,depth=.44,location=Vector((0,0,.12))+dirv*.22);o=bpy.context.object;o.rotation_euler=dirv.to_track_quat('Z','Y').to_euler();bpy.ops.object.shade_smooth();o.data.materials.append(chrome)
        bpy.ops.mesh.primitive_uv_sphere_add(radius=.086,location=Vector((0,0,.12))+dirv*.44,segments=48,ring_count=24);bpy.ops.object.shade_smooth();bpy.context.object.data.materials.append(chrome)
    elif which.startswith('btn') or which.startswith('round'):
        on=which[-1]=='1';c=(1,.27,.02) if which[0]=='b' else (1,.05,.012)
        m,t,b=mat('bt',(.055,.05,.047) if not on else (.5,.13,.01) if which[0]=='b' else (.45,.02,.01),.38,0,Coat_Weight=.5,Coat_Roughness=.15)
        if on:
            g=N(t,'ShaderNodeTexGradient',gradient_type='QUADRATIC_SPHERE');mp=coord(t,(.75,1.1,.6) if which[0]=='b' else (.95,.95,.5));t.links.new(mp,g.inputs[0]);r=N(t,'ShaderNodeMapRange');r.inputs['To Min'].default_value=.55;r.inputs['To Max'].default_value=1.25;t.links.new(g.outputs[1],r.inputs[0]);t.links.new(r.outputs[0],b.inputs['Emission Strength']);b.inputs['Emission Color'].default_value=(*c,1)
        if which[0]=='b':box(18,18,222,102,0,.05,black('bz',.35,.01),.03);box(24,24,216,96,.0,.2,m,.06,6)
        else:cyl(90,90,68,0,.08,chrome,.03);cyl(90,90,58,.0,.22,m,.06)
    light(-1.6,4,5,4,1.2,150 if W>100 else 130,(1,.96,.9));light(3,1,4,1,3,30,(.8,.88,1))
if hero:
    F='/usr/share/fonts/truetype/google-fonts/ofl/firasans/FiraSans-Medium.ttf';ink=mat('ink',(.012,.009,.006),.6)[0]
    def place(fn,x,y,z=.07):
        old=set(bpy.data.objects);fn();a,b=px(x,y)
        for o in set(bpy.data.objects)-old:
            if o.parent is None:o.location.x+=a;o.location.y+=b;o.location.z+=z
    L=['CANALE','GAIN','','BASSI','MEDI','ALTI','MICROFONO','GATE','','CASSA'];X=[142,258,344,434,544,654,764,874,962,1060];A=[-135,20,0,14,22,-5,-42,-80,0,0]
    for n,x,a in zip(L,X,A):
        if n=='':
            def tg():
                cyl(W/2,H/2,17,0,.07,chrome,.02,6);cyl(W/2,H/2,12.5,.05,.08,screwm,.03);dv=Vector((0,.62,.78));bpy.ops.mesh.primitive_cone_add(vertices=48,radius1=.052,radius2=.085,depth=.44,location=Vector((0,0,.12))+dv*.22);o=bpy.context.object;o.rotation_euler=dv.to_track_quat('Z','Y').to_euler();bpy.ops.object.shade_smooth();o.data.materials.append(chrome);bpy.ops.mesh.primitive_uv_sphere_add(radius=.086,location=Vector((0,0,.12))+dv*.44,segments=48,ring_count=24);bpy.ops.object.shade_smooth();bpy.context.object.data.materials.append(chrome)
            place(tg,x,434);continue
        if n in('CANALE','CASSA'):place(lambda:pointer_knob('C',math.radians(a)),x,434)
        else:
            def kk():
                pointer_knob('A');r=math.radians(90-a);bpy.ops.mesh.primitive_cube_add(size=1,location=(.2*math.cos(r),.2*math.sin(r),.465));o=bpy.context.object;o.scale=(.22,.03,.012);o.rotation_euler[2]=r;o.data.materials.append(emi('ptr',(1,.95,.85),.9))
            place(kk,x,434)
        for i in range(11):
            t=math.radians(90+135-27*i);p=px(x,434);bpy.ops.mesh.primitive_cube_add(size=1,location=(p[0]+.425*math.cos(t),p[1]+.425*math.sin(t),.072));o=bpy.context.object;o.scale=(.05,.014,.004);o.rotation_euler[2]=t;o.data.materials.append(ink)
        text(n,x,497,.075,.145,ink,F,.001)
    bpy.data.objects.remove  # niente
wd=bpy.data.worlds.new('w');sc.world=wd;wd.use_nodes=True;wd.node_tree.nodes['Background'].inputs[0].default_value=(.35,.38,.42,1);wd.node_tree.nodes['Background'].inputs[1].default_value=.16 if not sprite else .3
if sprite:
    t=wd.node_tree;tc=N(t,'ShaderNodeTexCoord');mp=N(t,'ShaderNodeMapping');mp.inputs['Rotation'].default_value=(0,0,0);sx=N(t,'ShaderNodeSeparateXYZ');t.links.new(tc.outputs['Generated'],sx.inputs[0]);a=N(t,'ShaderNodeMath',operation='MULTIPLY_ADD');t.links.new(sx.outputs[1],a.inputs[0]);a.inputs[1].default_value=.75;a.inputs[2].default_value=.5
    c=ramp(t,a.outputs[0],[(0,(.05,.045,.04)),(.42,(.16,.155,.15)),(.5,(.62,.60,.57)),(.62,(.85,.84,.82)),(1,(.25,.26,.28))]);t.links.new(c,t.nodes['Background'].inputs[0]);t.nodes['Background'].inputs[1].default_value=.75
cam=bpy.data.cameras.new('c');cam.type='ORTHO';cam.ortho_scale=max(W,H)/100;co=bpy.data.objects.new('c',cam);sc.collection.objects.link(co);co.location=(0,0,20);sc.camera=co
if hero:
    cam.type='PERSP';v=arg=='hero_v';cam.lens=40 if v else 44;W,H=(1080,1920) if v else (1920,1080);Q=float(sys.argv[3])
    from mathutils import Matrix
    co.location=(-2.6,-4.6,9.2) if v else (-3.0,-4.9,10.2);tg=Vector((-.95,.25,-.2)) if v else Vector((-.1,-.0,-.3))
    z=(co.location-tg).normalized();x=Vector((0,1,0)).cross(z).normalized();y=z.cross(x);co.rotation_euler=Matrix((x,y,z)).transposed().to_euler()
    cam.dof.use_dof=True;cam.dof.focus_distance=(tg-co.location).length;cam.dof.aperture_fstop=.2
    wd.node_tree.nodes['Background'].inputs[1].default_value=.05;light(-6,-4,6,3,3,110,(1,.9,.78),(-2,-1.5,0));bpy.ops.mesh.primitive_plane_add(size=80,location=(0,0,-3));bpy.context.object.data.materials.append(bpy.data.materials['wall'])
sc.render.engine='CYCLES';sc.cycles.samples=SP;sc.cycles.use_denoising=True;sc.cycles.max_bounces=10;sc.cycles.sample_clamp_indirect=6;sc.render.resolution_x=int(W*Q);sc.render.resolution_y=int(H*Q);sc.view_settings.view_transform='AgX';sc.view_settings.look='AgX - Medium High Contrast' ;sc.render.film_transparent=sprite
if which in('btn1','round1'):sc.view_settings.view_transform='Standard';sc.view_settings.look='None'
sc.render.image_settings.file_format='PNG';sc.render.image_settings.color_mode='RGBA' if sprite else 'RGB';sc.render.filepath=f'/home/claude/gfx/out_{PROD}/{arg}.png';bpy.ops.render.render(write_still=True)

import bpy,sys,math,random
from mathutils import Vector
arg=sys.argv[1];VAR=int(arg[5:]) if arg.startswith('ampli') and arg[5:].isdigit() else 1;hero=arg.startswith('hero');which='ampli' if hero or arg.startswith('ampli') else arg;SP=int(sys.argv[2]) if len(sys.argv)>2 else 48;Q=float(sys.argv[3]) if len(sys.argv)>3 else 2
bpy.ops.wm.read_factory_settings(use_empty=True);sc=bpy.context.scene
W,H={'top':(1200,170)}.get(which,(1200,590))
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
    c=bpy.data.curves.new('t','FONT');c.body=s;c.size=size;c.extrude=ext;c.bevel_depth=.006;c.align_x=al;c.align_y='CENTER';c.font=bpy.data.fonts.load(font);o=bpy.data.objects.new('t',c);sc.collection.objects.link(o);a,b=px(x,y);o.location=(a,b,z);c.materials.append(m);return o
def logo():
    m,t,b=mat('logo',(.85,.62,.30),.2,1);b.inputs['Emission Color'].default_value=(.9,.58,.24,1);b.inputs['Emission Strength'].default_value=.42;return m
GF='/usr/share/fonts/truetype/google-fonts/'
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
random.seed(4)
sprite=which in SPR or which.startswith('sel')
if which=='ampli':
    box(-50,-50,1250,640,-3.2,.1,mat('wall',(.035,.028,.024),.8)[0],0)
    w=wood('w') if VAR==1 else leather('w',{0:(.60,.50,.33),2:(.012,.040,.075),3:(.013,.012,.012),4:(.17,.010,.016)}[VAR]);fr=box(28,22,1172,572,-1.6,2.0,w,.14,8);cut(fr,74,64,1126,540,.12)
    box(60,50,1140,340,-1.55,.05,mat('back',(.022,.014,.010),.7)[0],0)
    box(74,300,1126,345,-1.5,.35,steel,.03) # telaio
    glass=mat('glass',(1,1,1),.02,0,Transmission_Weight=1.,IOR=1.3,Coat_Weight=.6,Coat_Roughness=.05)[0];fil=emi('fil',(1,.30,.045),55);gett=mat('gett',(.5,.5,.52),.12,1)[0];plate=mat('plate',(.055,.055,.06),.42,.8)[0];base=mat('base',(.02,.015,.012),.4)[0]
    def tube(x,big):
        r,h=(44,212) if big else (27,145);y1=300;y0=y1-h
        a,b=px(x,y1-10);
        bpy.ops.mesh.primitive_cylinder_add(vertices=48,radius=r*.86/100,depth=.3,location=(a,b,-.95),rotation=(math.pi/2,0,0));o=bpy.context.object;bpy.ops.object.shade_smooth();o.data.materials.append(base)
        # ampolla: solido di rotazione
        n=28;prof=[]
        for i in range(n+1):
            t=i/n;zz=.12+t*(h-14)/100;rr=r/100*(min(1,.80+.9*t) if t<.25 else 1.0) if t<.80 else r/100*math.sqrt(max(0,1-((t-.80)/.20)**2));prof.append((max(rr,.0005),zz))
        vs=[];fs=[];M=48
        for rr,zz in prof:
            for j in range(M):vs.append((rr*math.cos(j*2*math.pi/M),zz,rr*math.sin(j*2*math.pi/M)))
        for i in range(n):
            for j in range(M):fs.append((i*M+j,i*M+(j+1)%M,(i+1)*M+(j+1)%M,(i+1)*M+j))
        me=bpy.data.meshes.new('t');me.from_pydata(vs,[],fs);o=bpy.data.objects.new('t',me);sc.collection.objects.link(o);o.location=(a,b,-.95);me.materials.append(glass)
        for p in me.polygons:p.use_smooth=True
        q=o.modifiers.new('s','SOLIDIFY');q.thickness=.012
        ph=h*.52/100
        for s in(-1,1):
            bpy.ops.mesh.primitive_cube_add(size=1,location=(a+s*r*.36/100,b+.28+ph/2,-.95));o=bpy.context.object;o.scale=(r*.42/100,ph,r*.75/100);bpy.ops.object.transform_apply(location=False,scale=True);q=o.modifiers.new('b','BEVEL');q.width=.03;o.data.materials.append(plate)
        for dx,rad,hh in ((0,.020,ph*1.12),(-.05,.007,ph*1.2),(.05,.007,ph*1.2)):
            bpy.ops.mesh.primitive_cylinder_add(radius=rad,depth=hh,location=(a+dx,b+.28+hh/2,-.80+(.0 if dx==0 else .06)),rotation=(math.pi/2,0,0));bpy.context.object.data.materials.append(fil)
        for zz in (b+.25,b+.30+ph):
            bpy.ops.mesh.primitive_cylinder_add(radius=r*.72/100,depth=.02,location=(a,zz,-.95),rotation=(math.pi/2,0,0));bpy.context.object.data.materials.append(mat('mica',(.4,.36,.3),.3)[0])
        L=bpy.data.lights.new('p','POINT');L.energy=16 if big else 6;L.color=(1,.33,.07);L.shadow_soft_size=.12;o=bpy.data.objects.new('p',L);sc.collection.objects.link(o);o.location=(a,b+.45,-.45)
    for x in(334,446,754,866):tube(x,True)
    for x in(182,246,954,1018):tube(x,False)
    # trasformatore centrale
    box(520,120,680,300,-1.4,.9,black('tr',.35,.02),.06);box(505,190,695,215,-1.42,.98,brushed('trb',(.42,.33,.2),.3),.02)
    for i in range(15):
        x=92+i*72.6;bpy.ops.mesh.primitive_cylinder_add(vertices=24,radius=.016,depth=2.9,location=(px(x,205)[0],px(x,205)[1],.02),rotation=(math.pi/2,0,0));o=bpy.context.object;bpy.ops.object.shade_smooth();o.data.materials.append(brushed('bar',(.55,.42,.25),.22,1) if i==0 else bpy.data.materials['bar'])
    box(78,62,1122,72,-.1,.2,brushed('brs',(.62,.45,.24),.24),.03);box(78,330,1122,341,-.1,.2,bpy.data.materials['brs'],.03)
    p=box(74,342,1126,540,-.35,.42,brushed('pan',{0:(.030,.028,.027),1:(.72,.58,.38),2:(.62,.65,.68),3:(.035,.032,.030),4:(.74,.66,.50)}[VAR],.32),.03)
    for x in(92,1108):
        for y in(360,522):screw(x,y,.07)
    box(488,158,712,226,.0,.10,brushed('bdg',(.62,.45,.24),.24),.04);box(494,164,706,220,.06,.06,black('bdk',.18,.006),.03);text('TarafBox',600,193,.12,.40,logo(),GF+'ofl/archivoblack/ArchivoBlack-Regular.ttf',.05)
    light(-3,6,7,7,1.6,420,(1,.95,.88),(0,-1,0));light(5,2,8,2,5,90,(.75,.85,1));light(0,-6,5,9,1,150,(1,.85,.68));light(-7,2,3,.8,4,120,(1,.97,.92),(0,1,-1));light(7,2,3,.8,4,90,(.85,.92,1),(0,1,-1))
elif which=='pedali':
    m,t,b=mat('floor',(.02,.018,.016),.5);bb=wood('wf',.38);box(-50,-50,1250,640,-1.2,.1,bb,0)
    for i in range(4):
        y=62+i*138;box(8,y,1192,y+96,-.75,.35,black('rail',.5,.012),.05)
        for x in(26,1174):screw(x,y+48,-.40,7)
    cols=[(.70,.62,.46),(.10,.17,.065),(.24,.016,.02),(.015,.085,.13),(.50,.19,.03),(.035,.033,.045)]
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
    fr=box(28,16,1172,574,-1.6,2.0,leather('w',(.014,.013,.012)),.14,8);cut(fr,66,50,1134,372,.10);cut(fr,66,392,1134,546,.08)
    m,t,b=mat('tela',(.20,.13,.07),.9);v=coord(t,(1,1,1));br=N(t,'ShaderNodeTexChecker',Scale=26.0);t.links.new(v,br.inputs['Vector']);wv=N(t,'ShaderNodeTexWave',Scale=13.0,Distortion=.4);t.links.new(v,wv.inputs['Vector']);c=ramp(t,br.outputs[1],[(0,(.055,.040,.026)),(1,(.30,.205,.11))]);t.links.new(c,b.inputs['Base Color']);bump(t,b,br.outputs[1],.6,.03)
    box(50,40,1150,382,-.55,.06,m,0)
    for cx in(330,870):
        a,q=px(cx,211)
        for rr,zz,hh in((150,-.49,.012),(118,-.488,.010),(46,-.486,.03)):
            bpy.ops.mesh.primitive_torus_add(major_radius=rr/100,minor_radius=.045 if rr>50 else .09,location=(a,q,zz),major_segments=128);o=bpy.context.object;o.scale[2]=.35;bpy.ops.object.shade_smooth();o.data.materials.append(m)
    bz=brushed('brs',(.62,.45,.24),.24);box(62,46,1138,54,-.2,.2,bz,.03);box(62,368,1138,376,-.2,.2,bz,.03)
    box(50,386,1150,552,-.4,.4,brushed('pan',(.045,.045,.05),.38),.02)
    for x in(82,1118):
        for y in(408,530):screw(x,y,.0)
    box(500,64,700,104,-.42,.12,bz,.03);box(505,69,695,99,-.32,.05,black('bdk',.18,.006),.02);text('TarafBox',600,85,-.25,.26,logo(),GF+'ofl/archivoblack/ArchivoBlack-Regular.ttf',.03)
    light(-3,6,7,7,1.6,460,(1,.95,.88),(0,-1,0));light(6,1,7,1.6,5,130,(.8,.88,1));light(0,-7,6,10,3,200,(1,.88,.75))
elif which in('strumenti','jam'):
    box(-50,-50,1250,640,-2.2,.1,mat('wall',(.03,.025,.022),.8)[0],0);fr=box(22,18,1178,574,-1.4,1.7,wood('w'),.14,8);cut(fr,58,46,1142,546,.12)
    box(50,40,1150,552,-.5,.35,brushed('pan',(.045,.045,.05),.38),.02);bz=brushed('brs',(.62,.45,.24),.24)
    for x in(76,1124):
        for y in(64,528):screw(x,y,-.15)
    if which=='strumenti':box(90,268,1110,272,-.15,.04,bz,.01);text('TarafBox',600,505,-.13,.30,logo(),GF+'ofl/archivoblack/ArchivoBlack-Regular.ttf',.03)
    else:box(90,280,1110,284,-.15,.04,bz,.01);box(618,300,622,520,-.15,.04,bz,.01);box(248,218,952,262,-.16,.03,black('led',.3,.006),.02)
    light(-3,6,7,7,1.6,460,(1,.95,.88),(0,-1,0));light(6,1,7,1.6,5,120,(.8,.88,1));light(0,-7,6,10,3,260,(1,.88,.75))
elif which=='top':
    p=box(-20,-10,1220,176,-.5,.5,brushed('pan',(.06,.06,.065),.36),.03);cut(p,286,16,854,154,.08);box(270,6,870,164,-.48,.05,black('w',.6,.006),0)
    fr=box(276,8,864,162,-.02,.06,brushed('fr',(.30,.29,.28),.25),.03);cut(fr,288,18,852,152,.07)
    for x in(16,1184):
        for y in(18,152):screw(x,y,.0,8)
    text('TarafBox',36,42,.0,.40,logo(),GF+'ofl/archivoblack/ArchivoBlack-Regular.ttf',.03,'LEFT')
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
sc.render.image_settings.file_format='PNG';sc.render.image_settings.color_mode='RGBA' if sprite else 'RGB';sc.render.filepath=f'/home/claude/gfx/out/{arg}.png';bpy.ops.render.render(write_still=True)

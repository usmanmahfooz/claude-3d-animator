# Builds map.txt: country slabs (triangulated caps + rings), border lines, rivers, disputed mask.
import json, math, sys
import sys
# Natural Earth 1:50m GeoJSON folder (public domain, naturalearthdata.com). Usage: python prep.py <geo_folder>
G=(sys.argv[1] if len(sys.argv)>1 else 'geo').rstrip('/\\')+'/'
K=0.25; C=math.cos(math.radians(25)); LON0=79; LAT0=22
def P(lon,lat): return ((lon-LON0)*K*C, (lat-LAT0)*K)
BOX=(55,3,103,42)
def area(r): return 0.5*sum(r[i-1][0]*r[i][1]-r[i][0]*r[i-1][1] for i in range(len(r)))
def simplify(r,eps):
    # radial distance + drop collinear
    out=[r[0]]
    for p in r[1:]:
        if math.hypot(p[0]-out[-1][0],p[1]-out[-1][1])>eps: out.append(p)
    return out
def ear(r):
    pts=r[:]
    if area(pts)<0: pts=pts[::-1]
    idx=list(range(len(pts))); tris=[]
    def cr(a,b,c): return (b[0]-a[0])*(c[1]-a[1])-(b[1]-a[1])*(c[0]-a[0])
    def inside(p,a,b,c):
        return cr(a,b,p)>1e-12 and cr(b,c,p)>1e-12 and cr(c,a,p)>1e-12
    while len(idx)>3:
        n=len(idx); best=None
        for k in range(n):
            i0,i1,i2=idx[k-1],idx[k],idx[(k+1)%n]
            a,b,c=pts[i0],pts[i1],pts[i2]
            if cr(a,b,c)<=1e-14: continue
            if any(inside(pts[j],a,b,c) for j in idx if j not in (i0,i1,i2)): continue
            best=k; break
        if best is None:
            # no clean ear: drop the most reflex/degenerate vertex without a triangle
            best=min(range(n),key=lambda k:abs(cr(pts[idx[k-1]],pts[idx[k]],pts[idx[(k+1)%n]])))
            idx.pop(best); continue
        tris.append((idx[best-1],idx[best],idx[(best+1)%n])); idx.pop(best)
    if len(idx)==3: tris.append(tuple(idx))
    return pts,tris
cn=json.load(open(G+'ne_50m_admin_0_countries.geojson',encoding='utf-8'))
want={'Pakistan':'PAK','India':'IND','Bangladesh':'BGD','Afghanistan':'AFG','Iran':'IRN','China':'CHN','Nepal':'NPL','Bhutan':'BTN','Myanmar':'MMR','Sri Lanka':'LKA','Tajikistan':'TJK','Turkmenistan':'TKM','Uzbekistan':'UZB','Kyrgyzstan':'KGZ','Oman':'OMN','United Arab Emirates':'ARE','Thailand':'THA','Laos':'LAO'}
out=[]; raw={}
for f in cn['features']:
    a=f['properties']['ADMIN']
    if a not in want: continue
    g=f['geometry']; polys=g['coordinates'] if g['type']=='MultiPolygon' else [g['coordinates']]
    raw[want[a]]=polys
    for poly in polys:
        ring=poly[0]
        lon=[p[0] for p in ring]; lat=[p[1] for p in ring]
        if max(lon)<BOX[0] or min(lon)>BOX[2] or max(lat)<BOX[1] or min(lat)>BOX[3]: continue
        r=[P(*p) for p in ring[:-1]]
        if abs(area(r))<0.0015: continue
        r=simplify(r,0.012)
        if len(r)<3: continue
        pts,tris=ear(r)
        out.append(f"R {want[a]} {len(pts)} {len(tris)}")
        out.append(' '.join(f'{x:.4f} {y:.4f}' for x,y in pts))
        out.append(' '.join(f'{i} {j} {k}' for i,j,k in tris))
# shared borders (Radcliffe line): PAK-IND, BGD-IND
def border(A,B,eps=0.06):
    bs=[p for poly in raw[B] for p in poly[0]]
    segs=[]; cur=[]
    for poly in raw[A]:
        for p in poly[0]:
            near=min((p[0]-q[0])**2+(p[1]-q[1])**2 for q in bs)<eps**2
            if near: cur.append(P(*p))
            elif cur:
                if len(cur)>3: segs.append(cur)
                cur=[]
        if len(cur)>3: segs.append(cur)
        cur=[]
    return segs
for A in ('PAK','BGD'):
    for s in border(A,'IND'):
        out.append(f"L {A}IND {len(s)}"); out.append(' '.join(f'{x:.4f} {y:.4f}' for x,y in s))
rv=json.load(open(G+'ne_50m_rivers_lake_centerlines.geojson',encoding='utf-8'))
for f in rv['features']:
    n=f['properties']['name']
    if n not in ('Indus','Sutlej','Chenab','Ganges','Brahmaputra'): continue
    g=f['geometry']; ls=g['coordinates'] if g['type']=='MultiLineString' else [g['coordinates']]
    for l in ls:
        s=[P(*p) for p in l]
        out.append(f"V {n} {len(s)}"); out.append(' '.join(f'{x:.4f} {y:.4f}' for x,y in s))
# disputed (Kashmir) polygons
dp=json.load(open(G+'ne_50m_admin_0_breakaway_disputed_areas.geojson',encoding='utf-8'))
for f in dp['features']:
    pr=f['properties']; note=str(pr.get('NOTE_BRK'))
    g=f['geometry']; polys=g['coordinates'] if g['type']=='MultiPolygon' else [g['coordinates']]
    for poly in polys:
        ring=poly[0]; lo=sum(p[0] for p in ring)/len(ring); la=sum(p[1] for p in ring)/len(ring)
        if 72<lo<81.5 and 32<la<37.5 and ('Pakistan' in note or 'Siachen' in str(pr.get('NAME')) or 'Claimed by India' in note):
            s=[P(*p) for p in ring[:-1]]
            out.append(f"D {len(s)}"); out.append(' '.join(f'{x:.4f} {y:.4f}' for x,y in s))
open('map.txt','w').write('\n'.join(out)+'\n')
import collections; print(collections.Counter(l.split()[0]+(' '+l.split()[1] if l[0] in 'RL' else '') for l in out if l[0] in 'RLVD'))

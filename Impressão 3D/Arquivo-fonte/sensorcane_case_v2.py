"""SensorCane v2 - caixa parametrica (mm). Gera corpo + tampa em STL.
Eixos do modelo: X = ao longo da bengala (+X = ponta, -X = cabo) | Y = largura | Z = altura (olhos do sensor em +Z)
Rode: python3 sensorcane_case_v2.py   (precisa de: pip install trimesh manifold3d numpy)
"""
import numpy as np, trimesh
from trimesh.transformations import rotation_matrix as rot

# ---------- PARAMETROS (ajuste aqui) ----------
IN_X, IN_Y, IN_Z = 83.0, 60.0, 65.0   # cavidade interna (ja com a margem)
WALL       = 3.0     # espessura das paredes
R_OUT      = 8.0     # raio dos cantos externos (R interno = R_OUT - WALL)
CANE_D     = 14.0    # DIAMETRO DA BENGALA -> MEÇA COM PAQUIMETRO
CANE_CLR   = 0.4     # folga do canal
CANE_ANGLE = 35.0    # inclinacao da bengala em uso (graus acima do chao)
SENSOR_ELEV= 30.0    # elevacao desejada do feixe (graus acima do horizonte)
SENS_D     = 16.6    # furo de cada transdutor do HC-SR04
SENS_PITCH = 26.0    # distancia entre centros dos transdutores
JUMPER_D   = 6.0     # furo dos jumpers (raio 3 mm)
LED_D      = 3.2     # furo p/ LED de status de 3 mm
TIE_W, TIE_T = 9.0, 4.0   # tunel da abracadeira: largura x espessura (nylon ate 8 mm)
SCREW_PILOT, SCREW_CLEAR = 2.6, 3.4
# -----------------------------------------------
TILT = 90.0 - (SENSOR_ELEV + CANE_ANGLE)   # graus a inclinar, da perpendicular da bengala, rumo a PONTA (+X)

def box(sx, sy, sz, c=(0,0,0)):
    b = trimesh.creation.box((sx, sy, sz)); b.apply_translation(c); return b
def cyl(r, h, d, c, n=64):
    m = trimesh.creation.cylinder(radius=r, height=h, sections=n)
    z = np.array([0,0,1.0]); d = np.array(d, float); d /= np.linalg.norm(d); v = np.cross(z, d)
    if np.linalg.norm(v) > 1e-9:
        m.apply_transform(rot(np.arccos(np.clip(z@d,-1,1)), v/np.linalg.norm(v)))
    m.apply_translation(c); return m
U = lambda *m: trimesh.boolean.union(list(m), engine="manifold")
D = lambda a,*b: trimesh.boolean.difference([a,*b], engine="manifold")

def rprism(sx, sz, y0, y1, r):
    """prisma de cantos arredondados (arestas paralelas a Y), de y0 a y1"""
    L, cy = y1 - y0, (y0 + y1)/2
    parts = [box(sx-2*r, L, sz, (0,cy,0)), box(sx, L, sz-2*r, (0,cy,0))]
    for a in (-1,1):
        for b in (-1,1):
            parts.append(cyl(r, L, (0,1,0), (a*(sx/2-r), cy, b*(sz/2-r))))
    return U(*parts)

OX, OZ = IN_X + 2*WALL, IN_Z + 2*WALL
hx, hz = IN_X/2, IN_Z/2
body = D(rprism(OX, OZ, -IN_Y/2 - WALL, IN_Y/2, R_OUT),
         rprism(IN_X, IN_Z, -IN_Y/2, IN_Y/2 + 1, R_OUT - WALL))

# postes de parafuso nos cantos (concentricos com o canto interno)
rc = R_OUT - WALL
px, pz = hx - rc, hz - rc
posts = [cyl(rc, IN_Y, (0,1,0), (sx*px, 0, sz*pz)) for sx in (-1,1) for sz in (-1,1)]
pilots= [cyl(SCREW_PILOT/2, 14, (0,1,0), (sx*px, IN_Y/2 - 7, sz*pz)) for sx in (-1,1) for sz in (-1,1)]
body = U(body, *posts)

# "olhos" do sensor: luvas inclinadas que atravessam o topo e saem 4 mm como aro
t = np.radians(TILT); ax = np.array([np.sin(t), 0, np.cos(t)])
zc = hz + WALL/2
bez, holes = [], []
for sy in (-1,1):
    c = np.array([0, sy*SENS_PITCH/2, zc])
    bez.append(cyl(10.8, 16, ax, c - ax*(-4 + 8)))      # de 4 mm fora a 12 mm dentro
    holes.append(cyl(SENS_D/2, 40, ax, c))
body = U(body, *bez)

# apoio da bengala (embaixo): canal aberto + TUNEL OCO horizontal p/ abracadeira
zb = -OZ/2
r = (CANE_D + CANE_CLR)/2
tun_zc = zb - 2 - TIE_T/2
zax = tun_zc - TIE_T/2 - 2 - r
blk_h = (zb - (zax - r - 3))
saddles, cuts = [], []
for sx in (-1,1):
    x0 = sx*(hx - 14)
    saddles.append(box(18, 44, blk_h + 0.5, (x0, 0, zb - blk_h/2 + 0.25)))
    cuts.append(cyl(r, 30, (1,0,0), (x0, 0, zax)))
    cuts.append(box(30, r*1.8, r + 6, (x0, 0, zax - (r+6)/2)))      # abertura p/ encaixar a bengala
    cuts.append(box(TIE_W, 60, TIE_T, (x0, 0, tun_zc)))              # tunel oco da abracadeira (atravessa em Y)
body = U(body, *saddles)

# furos: sensor, pilotos, jumpers (lado do cabo), USB (lado da ponta), LED
cuts += holes + pilots
cuts.append(cyl(JUMPER_D/2, WALL*4, (1,0,0), (-OX/2, 0, 0)))
cuts.append(box(WALL*4, 12.5, 7.5, (OX/2, 0, -6)))
cuts.append(cyl(LED_D/2, WALL*4, (0,0,1), (-hx + 10, 0, hz)))
body = D(body, *cuts)

# tampa lateral com ressalto de encaixe
cover = rprism(OX, OZ, IN_Y/2, IN_Y/2 + WALL, R_OUT)
lip = []
for z in (-1,1): lip.append(box(2*(hx-11), 2.5, 1.2, (0, IN_Y/2 - 1.25, z*(hz-0.9))))
for x in (-1,1): lip.append(box(1.2, 2.5, 2*(hz-11), (x*(hx-0.9), IN_Y/2 - 1.25, 0)))
cover = U(cover, *lip)
cover = D(cover, *[cyl(SCREW_CLEAR/2, WALL*8, (0,1,0), (sx*px, IN_Y/2, sz*pz)) for sx in (-1,1) for sz in (-1,1)])

def to_print(m):
    m = m.copy(); m.apply_transform(rot(np.pi/2, (1,0,0))); m.apply_translation((0,0,-m.bounds[0][2])); return m
out = "/mnt/user-data/outputs/"
to_print(body).export(out+"sensorcane_v2_corpo.stl")
c = to_print(cover); 
c.apply_transform(rot(np.pi, (1,0,0))); c.apply_translation((0,0,-c.bounds[0][2]))   # tampa com a face lisa p/ baixo
c.export(out+"sensorcane_v2_tampa.stl")
trimesh.util.concatenate([body, cover]).export(out+"sensorcane_v2_montado.stl")
print("inclinacao TILT=%.1f deg | corpo ok=%s tampa ok=%s" % (TILT, body.is_watertight, cover.is_watertight))
print("corpo (X,Y,Z):", body.extents.round(1), "| tampa:", cover.extents.round(1))

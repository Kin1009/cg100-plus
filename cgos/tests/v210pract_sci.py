"""v210practest.py: what the answer to each science question of Practise has to be, from what the question shows and nothing else.
Not from CG100+'s own equations: the laws as a textbook has them, in SI units. A line is a form, then an expression for each of its ways
(practise_sci.inc), | between them. a, b, c ... are the numbers in the order shown, in SI units (chemistry: volumes in dm3, moles per dm3, masses in g); S the
words shown (choices, formulas); the constants are those of AQA's data sheets."""
import math, re
from math import pi, sqrt, log10, log, exp, sin, cos, tan, asin, atan, radians, degrees

G, NA, H, C0, E, ME, MP, U, KB, EPS, BIGG, SIG = 9.81, 6.02e23, 6.63e-34, 3e8, 1.6e-19, 9.11e-31, 1.673e-27, 1.661e-27, 1.38e-23, 8.85e-12, 6.67e-11, 5.67e-8
EARTH, REARTH, SUN, YEAR, PC, LY = 5.97e24, 6.37e6, 1.99e30, 3.156e7, 3.08e16, 9.46e15
AR = dict(H=1, C=12, N=14, O=16, Na=23, Mg=24.3, Al=27, S=32.1, Cl=35.5, K=39.1, Ca=40.1, Fe=55.8, Cu=63.5, Zn=65.4, Br=79.9, Ag=107.9, I=126.9, Ba=137.3, P=31, Mn=54.9)
# a constant the question does not show, or a number of animals: what is typed may be 0.5 % away (the recipe has a * for that)
HIDDEN = re.compile(r'\b(G|NA|H|C0|E|ME|MP|U|KB|EPS|BIGG|SIG|EARTH|SUN|YEAR|PC|LY|mr)\b|8\.31|1\.67|2\.9e|2\.512')
def mr(f):
    """the Mr of a formula: brackets, and water after a dot"""
    f = f.translate(str.maketrans('₀₁₂₃₄₅₆₇₈₉', '0123456789'))
    if '.' in f: return sum(mr(p) for p in f.split('.'))
    k = re.match(r'(\d+)(.*)', f)
    if k: return int(k[1]) * mr(k[2])
    f = re.sub(r'\(([^()]*)\)(\d*)', lambda g: g[1] * int(g[2] or 1), f)
    return sum(AR[e] * int(n or 1) for e, n in re.findall(r'([A-Z][a-z]?)(\d*)', f))
def ph2(h): return -log10(h)

FORMULAS = r'''
C Moles: a/mr(S[0]) | a*mr(S[0]) | a*b | a/mr(S[0])/b
C Reacting Mass, Yield: a/b*d/c*e | f/(a/b*d/c*e)
C Titration: a*b*d/c/e | a*b*d/c/e
C Dilution: a*b/c | b*c/a | a*b/c-b
C Ideal Gas pV=nRT: a*b/1000/d/c | a*d*c/b*1000 | a/(d*b/1000/e/c)
C Gas Volume (24 dm³): a*24 | a/24 | a/mr(S[0])*24
C Overall Yield: a*b | a*b*c
C Atom Economy: a*b/(c*d) | a*b/(c*d+e*f)
C % Uncertainty: a/b | a*b/c
C Time of Flight: c*sqrt(a*1e-3/NA/2/b) | 2*a*(c/b)**2*NA*1000
C Protons and Electrons: b-a | a-c
C Calorimetry q=mcΔT: a*b*c | a*b*(d-c) | -a*b*c/(d/mr(S[0]))
C Stability of Benzene: c-a*b
C Enthalpy of Solution: a+b*d+c*e
C Gibbs Free Energy: a-c*b | a/b
C ΔG Against T Graph: -(d-b)/(c-a)
C Rate Equation: a*b**c | a*b**c*d**e | a/b**c/d**e
C Arrhenius Equation: a*exp(-b/d/c) | -d*c*log(a/b)
C Arrhenius: Two k: e*log(c/a)/(1/b-1/d)
C ln k Graph: Gradient: -a*b
C pH and [H⁺]: ph2(a) | 10**-a | b/10**-a
C pH of a Strong Acid: ph2(a*b) | ph2(a*b) | ph2(a*b/c*d)
C pH of a Strong Base: ph2(c/(a*b)) | ph2(c/(a*b))
C Kw of Pure Water: ph2(sqrt(a)) | 10**(-2*a)
C Weak Acid: Ka, pH: ph2(sqrt(a*b)) | (10**-b)**2/a | 10**-a
C Buffer: ph2(a*b*c/(d*e))
C Strong Acid + Base: ph2((a*b-c*d)/(b+d)) if a*b>c*d else 14+log10((c*d-a*b)/(b+d))
C Cell EMF: a-b | a+b
C Colour: ΔE=hf: b*C0/a | b*C0/a | b*C0/a*c
C Rf Value: a/b | a*b
C Mr from a Formula: mr(S[0]) | mr(S[0]) | mr(S[0])
B Dilution, Stock: b*c/a | c-b*c/a
B Serial Dilution: a/b**c | a/b**c
B Mass in a Solution: a*b | a/b
B Rate: (b-a)/c | (b-a)/c
B Rate=1/Time: 1/a | b/a
B Temperature, Q₁₀: (c/a)**(10/(d-b))
B Rf Value: a/b | a*b
B DNA: % of Bases: a | .5-a | .5-a
B DNA to Amino Acids: a/3 | a*3
B Magnification: a/b | a/b | a*b
B Scale Bar: a/b | c/(a/b)
B Eyepiece Graticule: a*b/c | d*a*b/c
B Mitotic Index: a/b | a/b*c
B Counting Cells: a/b*c | a/b*c*d
B Water Potential: a+b | a-b | a-b
B Surface Area: Volume: 6*a*a | 2*(a*b+b*c+a*c) | 6/(a*100) | 4/3*pi*(a/2)**3
B Circle: Area: pi*(a/2)**2 | pi*a
B Cardiac Output: a*b | b/a | b/a
B Ejection Fraction: b/a | a*b
B Pulmonary Ventilation: a*b | b/a | b/a
B Potometer, Bubble: pi*(a/2)**2*b | pi*(a/2)**2*b/c
B Meiosis: Combinations: 2**(a/2) | 2**a
B Production: NPP=GPP-R: a-b | a-b
B Consumers: N=I-(F+R): a-b-c | (a-b-c)/a
B Transfer Efficiency: b/a | a*b
B Respiratory Quotient: a/b
B Calorimeter: Energy: a*d*(c-b) | a*b*c/d
B Light, Inverse Square: a*(b/c)**2
B Speed (Impulse): a/b | a/b
B Refractory Period: 1/a | 1/a
B Dose for Body Mass: a*b | a*b/c
B Hardy-Weinberg: 1-sqrt(a) | 2*sqrt(a)*(1-sqrt(a)) | 2*sqrt(1-a)*(1-sqrt(1-a)) | 2*sqrt(a/b)*(1-sqrt(a/b))*b
B Allele Frequencies: (2*a+b)/2/(a+b+c)
B Mark and Recapture: a*b/c
B Quadrats, Density: a/b | a/b/c**2*d
B Population Growth: c/b | a*2**(c/b)
B Log Scale: log10(a) | 10**a
B PCR: Copies of DNA: a*2**b | a*2**b
B Restriction Fragments: a | a+1
B Percentage: a/b | a*b
B Percentage Change: (b-a)/a | (b-a)/a
B % Uncertainty: a/b
B Gradient, y=mx+c: (d-b)/(c-a) | b-(d-b)/(c-a)*a
P Gradient of a Graph: (d-b)/(c-a) | b-(d-b)/(c-a)*a
P Change, %, Ratio: (b-a)/a | a/(1+b)
P Proportional, Powers: d*(c/b)**a | d*(c/b)**a | d*(c/b)**a
P Specific Charge: a*E/((a+b)*1.67e-27) | a*E/(b*1.67e-27)
P Nuclide After Decays: a-4*c | b-2*c+d
P Photons: b*a | b*C0/a | b*C0/a | b*a/(c*C0)
P Photoelectric Effect: a/H | H*a-b | (H*C0/a-b)/E | sqrt(2*(H*C0/a-b)/ME)
P Energy Levels: a-b | (a-b)/H | H*C0/(a-b)
P de Broglie Wavelength: H/(ME*a) | H/(MP*a) | H/(ME*a) | H/sqrt(2*ME*E*a)
P Annihilation, Pairs: a+b | (a+b)/H | 2*(a+b)
P Wave Speed and Phase: a/b | b/a | 360*c*b/a%360
P Stationary Waves: 2*b/a | 2*b/a*c | a/2/b*sqrt(c/d)
P Double Slit: a*c/b | a*c/b | a*(c/d)/b
P Diffraction Grating: degrees(asin(c*b*a)) | sin(radians(c))/a/b | int(1/a/b)
P Refraction, Critical: degrees(asin(a*sin(radians(c))/b)) | degrees(asin(a*sin(radians(c))/b)) | degrees(asin(b/a))
P Speed in a Material: C0/a | b/a | b*a/C0
P Components: a*cos(radians(b)) | a*sin(radians(b)) | sqrt(a*a+b*b)
P Constant Acceleration: a+b*c | a*c+b*c*c/2 | (b*b-a*a)/2/c | (-a+sqrt(a*a+2*c*b))/c
P Projectile Motion: sqrt(2*b/G) | a*sqrt(2*b/G) | (a*sin(radians(b)))**2/2/G | a*a*sin(radians(2*b))/G
P Newton's Second Law: a*b | (a-b)/c | a*(G+b) | a*G*sin(radians(b))+c+a*d
P Momentum, Collisions: (a*b+c*d)/(a+c) | (a*b+c*d-a*e)/c | (a*b*b+c*d*d)/2-(a*b+c*d)**2/2/(a+c)
P Impulse and Force: a*(c-b) | a*(c-b)/d | a*(c-b)
P Kinetic Energy: a*b*b/2 | sqrt(2*b/a) | a*b
P Energy Conservation: sqrt(a*a+2*c*b) | a*d*c | a*e*c+a*(b*b-d*d)/2
P Work and Efficiency: a*b | a*b/c | a/b | a*b
P Density: b/a | a*b | 4/3*pi*(a/2)**3*b
P Pressure: a/b | a*c*b | b/a/c
P Springs: Hooke's Law: a*b | a/b | a*b*b/2 | a*c/b
P Young Modulus: a/(pi*b*b/4) | b/a | a*c/(pi*b*b/4)/d | b*d/(pi*c*c/4)/a
P Current, V, R, Power: a/b | b/a | a*b | a*b*c
P Resistivity: c*pi*a*a/4/b | c*a/(pi*b*b/4) | a*pi*b*b/4/c
P Potential Divider: a*c/(b+c) | b*c/(a-c) | a/(b+c)
P EMF, Internal R: a/(b+c) | a-b*c | (a-b)/c
P EMF: Two Readings: (a-c)/(d-b) | a+b*(a-c)/(d-b)
P Resistor for an LED: (a-b)/c | (a-b)*c
P Circular Motion: b*b/a | 2*pi*a/b | a*c*c/b | (2*pi*a)**2*b
P Banked, Vertical: a*b*b/c-a*d | a*d-a*b*b/c | degrees(atan(a*a/b/c))
P SHM: 2*pi/b*a | (2*pi/b)**2*a | 2*pi/b*sqrt(a*a-c*c)
P Pendulum and Spring: 2*pi*sqrt(a/b) | 2*pi*sqrt(a/b) | b*(a/2/pi)**2
P Heating, Melting: a*b*(d-c) | a*b | a*b*(d-c)/e
P Mixing Hot and Cold: (a*b*c+d*e*f)/(a*b+d*e)
P Ideal Gas: a*b/8.31/c | a*8.31*b/c | a*b/8.31/c*d
P Gas Before and After: a*b/c | a*c/b | a*c/b | a*b/c*e/d
P Speed of Molecules: 1.5*KB*a | sqrt(3*8.31*a/b)
P Gravity: Force, g, V: BIGG*a/b**2 | BIGG*EARTH/(REARTH+a)**2 | BIGG*EARTH*a/(REARTH+b)**2
P Orbits, Satellites: sqrt(BIGG*EARTH/(REARTH+a)) | 2*pi*sqrt((REARTH+a)**3/BIGG/EARTH) | (BIGG*EARTH*a*a/4/pi**2)**(1/3)
P Two Orbits Compared: a*(c/b)**1.5
P Point Charges: a*b/4/pi/EPS/c**2 | a/4/pi/EPS/b**2 | a/4/pi/EPS/b
P Closest Approach: 2*a*E*E/4/pi/EPS/b
P Uniform Field: a/b | E*a/b | sqrt(2*E*a/ME)
P Capacitor: Q, V, E: a*b | a*b*b/2 | a/b
P Plate Capacitor: EPS*a/b | EPS*c*a/b
P Capacitor Discharge: a*b | a*exp(-d/b/c) | log(2)*a*b
P Force on a Wire: a*b*c | a*b*c*sin(radians(d)) | a/b/c
P Charge in a Field: b*E*a | ME*a/b/E | a*E/2/pi/MP
P Velocity Selector: a/b | a/b/c
P Flux and Linkage: a*b | a*b*c | a*b*c*cos(radians(d))
P Induced EMF: a*b*c | a*b*(c-d)/e
P Rotating Coil: a*b*c*2*pi*d | a*b*c*2*pi*d/sqrt(2)
P AC: rms, Oscilloscope: a/sqrt(2) | a*a/b | a*b/sqrt(2) | 1/a/b
P Transformer: c*b/a | a*c/b | a*b
P Power Lines: a/b | (a/b)**2*c
P Half-Life and Decay: a*.5**(c/b) | log(2)/a | a*.5**(c/b) | -b*log(a)/log(2)
P Activity: a*b | a*log(2)/b | a/b
P Count Rate, Dead Time: a/b-c/d
P Inverse Square Law: a*(b/c)**2 | a/4/pi/b**2
P Nuclear Radius: b*a**(1/3) | b*(c/a)**(1/3)
P Binding Energy: (a*1.00728+(b-a)*1.00867)*U-c | (a*1.00728+(b-a)*1.00867-c/U)*931.5/b*1e6*E
P E=mc²: a/U*931.5e6*E | a*C0**2 | a*C0**2/b
P Telescope: a/b | a+b | a/(b+1)
P Telescope Resolution: a/b
P Magnitude, Distance: a-5*log10(b/PC/10) | 10**((a-b+5)/5)*PC | 10**((a+19.3+5)/5)*PC
P Parallax: PC/a | 3.26*LY/a
P Brightness of Stars: 2.512**(a-b)
P Star: Wien and Stefan: 2.9e-3/a | 2.9e-3/a | 4*pi*a*a*SIG*b**4
P Two Stars Compared: a*a*(b/c)**4
P Doppler, Red Shift: (b-a)/a | (b-a)/a*C0 | a*C0
P Hubble's Law: a/b | a*C0/b | 1/a*PC/PC
P Black Hole: 2*BIGG*a/C0**2
P Lens Equation: 1/a | 1/(1/a-1/b) | 1/(1/a-1/b)/b
P Glasses for an Eye: -1/a | 1/b-1/a
P Sound Level in dB: 10*log10(a/b) | b*10**(a/10)
P Ultrasound Reflection: ((b-a)/(b+a))**2 | a*b
P Ultrasound Scan: a*b/2 | a/b
P X-ray Absorption: log(2)/a | a*exp(-b*c) | .5**(b/a)
P X-ray Tube: E*a | H*C0/E/a | a*b
P Effective Half-Life: 1/(1/a+1/b) | 1/(1/b-1/a)
P Angular Acceleration: (b-a)/c | (a+b)/2*c | a*b
P Rotational Energy: a*b*b/2 | a*b | a*b
P Angular Impulse: a*b | b+c*d/a
P Joined Flywheels: (a*b+c*d)/(a+c) | (a*b*b+c*d*d)/2-(a*b+c*d)**2/2/(a+c)
P First Law, W=pΔV: a-b | a*(c-b)
P Adiabatic, Isothermal: a*b**c | a*b**(c-1) | a*b/c
P Heat Engine, COP: 1-b/a | b/a | a/b
P Relativity: 1/sqrt(1-a*a) | b/sqrt(1-a*a) | b*sqrt(1-a*a)
P Op-Amp: -a/b | -a/b*c | (1+a/b)*c
P Pulses: Rate, Duty: a/b | a/(a+b)
P LC Filter, Q Factor: 1/2/pi/sqrt(a*b) | a/b
P Digital Sampling: 2**a | a*b | a*b*c/8
P AM and FM Bandwidth: 2*a | 2*(a+b)
G Percentage Change: a*(1+b) | a*(1-b) | b/(1+a)
G Percentage of Amount: a*b | b/a
G Simple Interest: a*b*c | a*(1+b*c)
G Map Scale: a*b | b/a
G Speed, Distance, Time: a/b | a*b | a/b | a/b
G Density, Mass, Volume: b/a | a*b | b/a
G Pressure, Force, Area: a/b | a*b | a/b
G Population Density: a/b | a*b
G Right-Angled Triangle: sqrt(a*a+b*b) | sqrt(a*a-b*b) | a*sin(radians(b)) | degrees(atan(a/b))
G Area: 1/2 ab sin C: a*b*sin(radians(c))/2 | 2*c/a/sin(radians(b))
G Sine Rule: a*sin(radians(c))/sin(radians(b))
G Regular Polygon: 360/a | 180-360/a | 180*(a-2) | 360/a
G Cylinder: pi*a*a*b | 2*pi*a*b | 2*pi*a*(a+b)
G Cone: pi*a*a*b/3 | pi*a*b | sqrt(a*a+b*b)
G Sphere, Hemisphere: 4/3*pi*a**3 | 4*pi*a*a | 2/3*pi*a**3
G Pyramid: a*a*b/3
G Circle: 2*pi*a | pi*a*a | pi*a*a/4 | a/2/pi
G Arc, Sector (Degrees): b/360*2*pi*a | b/360*pi*a*a | b/360*2*pi*a+2*a
G Area of a Shape: a*b/2 | (a+b)/2*c | 2*c/(a+b)
G Capture, Recapture: a*b/c
G Index Numbers: b/a*100 | a*b/100
'''
TABLE = {}
for l in FORMULAS.strip().split('\n'):
    s, l = l[0], l[2:]
    name, ways = l[:l.rindex(': ')], l[l.rindex(': ') + 2:]
    TABLE[s, name] = [w.strip() for w in ways.split(' | ')]

PRE = dict(k=1e3, M=1e6, G=1e9, m=1e-3, n=1e-9, p=1e-12, c=1e-2)
PRE['µ'] = 1e-6
UNITS = {'': 1, '%': .01, 'g': 1e-3, 'kg': 1, 'mg': 1e-6, 'kJ': 1e3, 'MW': 1e6, 'h': 3600, 'min': 60, 'ms': 1e-3, 'days': 86400, 'years': YEAR, 'eV': E, 'MeV': 1e6 * E,
         'u': U, 'pc': PC, 'Mpc': 1e6 * PC, 'ly': LY, 'arcsec': 1, 'Suns': SUN, 'c': 1, 'cm²': 1e-4, 'mm²': 1e-6, 'mm³': 1e-9, 'cm³': 1e-6, 'dm³': 1e-3, 'm³': 1, 'min⁻¹': 1 / 60, 'rev min⁻¹': 1 / 60,
         'per mm': 1e3, 'per cm³': 1e6, 'g mol⁻¹': 1e-3, 'g m⁻¹': 1e-3, 'g cm⁻³': 1e3, 'g/cm³': 1e3, 'g dm⁻³': 1, 'mg cm⁻³': 1, 'mg kg⁻¹': 1e-6, 'km/h': 1 / 3.6, 'km²': 1e6, 'per km²': 1e-6,
         'km s⁻¹': 1e3, 'km s⁻¹ Mpc⁻¹': 1e3 / 1e6 / PC, 'J K⁻¹ g⁻¹': 1e3, 'kJ mol⁻¹': 1e3, 'kJ g⁻¹': 1e6, 'cm³ min⁻¹': 1e-6 / 60, 'dm³ min⁻¹': 1e-3 / 60, 'mm³ min⁻¹': 1e-9 / 60,
         'J cm⁻³ °C⁻¹': 1e6, 'MB': 1e6, 'pF': 1e-12}
CHEM = {'cm³': 1e-3, 'dm³': 1, 'm³': 1e3, 'g': 1, 'J K⁻¹ g⁻¹': 1}
def factor(unit, chem):
    """a number in this unit times this is SI (chemistry: dm3 where SI has m3, grams where it has kg)"""
    if chem and unit in CHEM: return CHEM[unit]
    if unit in UNITS: return UNITS[unit]
    if len(unit) > 1 and unit[0] in PRE and unit[1:] in ('m', 'g', 's', 'J', 'W', 'V', 'A', 'N', 'Pa', 'Hz', 'F', 'H', 'T', 'Ω', 'C', 'Bq'): return PRE[unit[0]]
    return 1            # (SI already, or a unit both sides have)

def right(subject, name, way, nums, words, unit):
    """nums: [(number, unit)]. What the answer in this unit has to be"""
    chem = subject == 'C'
    v = dict(zip('abcdefgh', (x * factor(u, chem) for x, u in nums)))
    return eval(TABLE[subject, name][way], globals(), dict(v, S=words)) / factor(unit, chem)

from scipy.io.wavfile import read,write
import numpy as np
R=48000;v=np.load('speech.npy')
a=np.zeros((len(v),2),'f')
st=np.loadtxt('stamps')[:,1]/20
rng=np.random.default_rng(198)
def put(t,b,vol,fade=.008,pan=0):
 i=int(t*R);b=b[:len(v)-i].copy()
 if b.ndim==1:b=b[:,None]
 n=min(int(fade*R),len(b)//2)
 b=b.astype('f')*vol
 b[:n]*=np.linspace(0,1,n)[:,None];b[-n:]*=np.linspace(1,0,n)[:,None]
 a[i:i+len(b)]+=b*np.array([1-pan,1+pan])
b=read('B.wav')[1].astype('f')/32768
for i,j,s in [(0,20,0),(21,35,51),(37,46,65),(48,60,21),(61,73,0),(74,87,96),(88,99,49),(101,110,17),(110,119,121)]:
 e=st[j] if j<119 else len(v)/R
 y=b[int(s*R):int((s+e-st[i])*R)]
 put(st[i],y,.021/np.std(y),.74)
def ring(t):
 r=np.arange(int(R*1.7))/R
 y=sum(np.cos(6.283*f*r)*np.exp(-r*d)*p for f,d,p in [(1340,3,1),(2128,5,.46),(3560,7,.28),(1346,4,.5)])
 put(t,y,.11,.001)
for i in [22,35,46]:ring(st[i]-.91);ring(st[i]-.765)
for i in [0,25,28,29,30,40,41,42,43,51,52,53,54,55,56,76,77,78,79,80,81,82,83,84,85,86,116,117,118]:
 fast=i==0 or i>75
 for t in np.arange(st[i],st[i+1] if i<118 else 391,.182 if fast else .384):
  x=np.arange(int(.119*R))/R
  put(t,np.exp(-x*37)*(np.sin(x*(1050-3100*x))+.46*rng.normal(size=len(x))),.073 if fast else .036,.003,rng.uniform(-.38,.38))
for i in [4,21,34,45,61,73,87,100,107,116]:
 x=np.arange(int(.28*R))/R
 n=np.convolve(rng.normal(size=len(x)),np.ones(25)/5,mode='same')
 put(st[i]-.145,n*np.sin(x*11)**4,.046,.02)
for i in [32,33,34,59,101,112,114,116,117]:
 x=np.arange(int(.19*R))/R
 put(st[i]+.24,np.sin(x*(2350+7900*x))*np.exp(-x*19),.075,.002)
for i in range(0,len(a),R):
 a[i:i+R]=np.tanh((a[i:i+R]+v[i:i+R,None])*1.37)
write('mix.wav',R,(a*31600).astype('int16'))

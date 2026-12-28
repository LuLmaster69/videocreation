import numpy as np,json,math
from scipy.io.wavfile import read,write
from scipy.ndimage import gaussian_filter1d
L=json.load(open('lines.json'));rate=48000;fps=20;step=2400
def load(k):
 r,x=read(k+'.wav');assert r==rate
 return x.mean(axis=1)/32768
D={k:load(k) for k in 'GMTSB'}
for k in 'GMTS':
 lines=[l for l in L if l['k']==k]
 x=D[k]
 z=np.sqrt(np.mean(x[:len(x)//480*480].reshape(-1,480)**2,axis=1))
 low=gaussian_filter1d(z,5)
 prev=0
 for l in lines:
  a,b=l['a'],l['b']
  mid=round((b+.375)*100)
  end=mid-32+np.argmin(low[mid-32:mid+33]+.000013*np.abs(np.arange(len(low[mid-32:mid+33]))-32))
  if low[end]>.005:print('edge',l['i'],round(low[end],3))
  idx=np.where(z[prev:end]>.008)[0]
  if len(idx)==0:print('empty',l);continue
  y=x[max(prev,prev+idx[0]-10)*480:min(end,prev+idx[-1]+15)*480].copy()
  if len(y)/rate <(b-a)*.56:print('short',l['i'],l['t'],len(y)/rate)
  prev=end;y[:480]*=np.linspace(0,1,480);y[-480:]*=np.linspace(1,0,480)
  l['y']=y*min(6,.112/np.std(y))
import textwrap
start=0;frames=[];stamps=[];events=[];speech=np.zeros(470*rate,np.float32)
srt=open('lines.srt','w')
def tm(n):
 z=round(n*1000/fps);return f'{z//3600000:02}:{z//60000%60:02}:{z//1000%60:02},{z%1000:03}'
for l in L:
 i=l['i'];k=l['k'];y=l['y'];pre=4 if i not in (0,4,22,37,61,87,101) else 11
 gap=4 if i<110 else 2
 if i in [3,16,21,34,45,50,59,60,73,78,86,90,92,94,98,100,107,109,118]:gap=19 if i!=118 else 38
 nf=math.ceil(len(y)/step)+pre+gap
 stamps.append((i,start,nf))
 a=(start+pre)*step;speech[a:a+len(y)]=y
 v=np.pad(y,(step*pre,step*nf-step*pre-len(y))).reshape(nf,step)
 spec=np.abs(np.fft.rfft(v*np.hanning(step)))**2
 rms=np.sqrt(spec[:,7:178].sum(1))
 op=gaussian_filter1d(np.clip((rms/np.percentile(rms,91)-.044)*1.35,0,1)**.65,.46)
 rnd=gaussian_filter1d(np.clip((spec[:,11:41].sum(1)/(1+spec[:,10:160].sum(1))-.4)*1.85,0,1),.7)
 stress=gaussian_filter1d(op,2)
 for j in range(nf):frames.append(f"{i} {'GMTS'.index(k)} {(start+j)/fps} {j/fps} {nf/fps} {op[j]:.3f} {rnd[j]:.3f} {stress[j]:.3f}\n")
 print(i+1,tm(start+pre-2)+' --> '+tm(start+nf-max(1,gap-6)),textwrap.fill(l['t'],47),'',sep='\n',file=srt)
 start+=nf
print(start,start/fps)
np.savetxt('stamps',stamps,fmt='%d')
np.save('speech',speech[:start*step])
for j,chunk in enumerate(np.array_split(frames,16)):open('f%02d'%j,'w').writelines(chunk)

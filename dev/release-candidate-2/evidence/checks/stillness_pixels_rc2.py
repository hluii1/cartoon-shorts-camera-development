import subprocess,numpy as np
for n,start,end in [("reveal",3.6,6.0),("walk_one_take",4.3,8.0)]:
    raw=subprocess.run(['ffmpeg','-v','error','-i',f'out/{n}/{n}_preview.mp4','-f','rawvideo','-pix_fmt','gray','-'],capture_output=True).stdout
    f=np.frombuffer(raw,np.uint8).reshape(-1,960,540).astype(np.int16)
    for label,region in [("top strip",f[:,:150,:]),("left edge",f[:,:,:40])]:
        for a,b,t in [(start,end,"silence"),(1.5,3.0,"moving, for scale")]:
            i,j=round(a*30),round(b*30); d=[np.abs(region[k]-region[i]).mean() for k in range(i,j)]
            print(f"{n} {label} {t} {a}-{b}s: max mean difference {max(d):.3f}")

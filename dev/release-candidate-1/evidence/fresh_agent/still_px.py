import subprocess,sys,numpy as np
v=sys.argv[1]
raw=subprocess.run(['ffmpeg','-v','error','-i',v,'-f','rawvideo','-pix_fmt','gray','-'],capture_output=True).stdout
f=np.frombuffer(raw,np.uint8).reshape(-1,960,540).astype(np.int16)
top=f[:,:170,:]            # sign and awning: nobody stands there in the two-shots
for a,b in [(0,2.5),(2.75,6.3),(8.1,9.2)]:
    i,j=round(a*30),round(b*30)
    d=[np.abs(top[k]-top[i]) for k in range(i,j)]
    print(f"{a}-{b}s frames {i}-{j-1}: max mean diff {max(x.mean() for x in d):.3f}, max share of pixels changed >12: {max((x>12).mean() for x in d)*100:.3f}%")

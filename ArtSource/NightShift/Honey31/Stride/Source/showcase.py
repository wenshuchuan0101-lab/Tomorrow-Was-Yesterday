"""Edit a compact split screen and show two skinning passes with the same camera."""
from cinema import *
def hstack(num,tags,filename):
    inputs=[]
    n=32 if num==1 else 28
    g=[]
    for id,(tag,title) in enumerate(tags):
        ps=bank(num,tag)
        inputs+=['-threads',3,'-framerate','60','-i',ps[0].parent/'f_%04d.png']
        g.append(f"[{id}:v]scale=1152:648:flags=lanczos:in_range=full:out_range=limited:out_color_matrix=bt709,format=yuv420p,drawtext=fontfile='C\\:/Windows/Fonts/msyhbd.ttc':fontsize=25:text='{title}':fontcolor=0x26423D:x=36:y=31:box=1:boxcolor=0xFCF8ED@0.87:boxborderw=8|14|10|14[v{id}];")
    g.append(f'[v0][v1]hstack=2,drawbox=x=1151:y=0:w=2:h=ih:color=0xF6F2E5:t=fill,split=2[v][s];[v]loop=loop=4:size={n}:start=0,trim=end_frame={5*n},settb=1/60,setpts=N[a];[s]loop=loop=2:size={n}:start=0,trim=end_frame={3*n},settb=1/60,setpts=N*4,fps=60:round=up,tpad=stop=6:stop_mode=clone,trim=end_frame={12*n},settb=1/60,setpts=N[b];[a][b]concat=n=2:v=1:a=0[out]')
    out=dest/(kind(num)+'-'+filename+'.mp4')
    run(*inputs,'-filter_complex_threads','4','-filter_complex',''.join(g),'-map','[out]','-r','60',*codec(14),out)
    verify(out,n*17)
if __name__=='__main__':
    for arg in sys.argv[1:]:
        if arg[0]=='m':hstack(int(arg[1]),[('csmap','形变分区'),('cs','完整被毛')],'Layers')
        elif arg[0]=='b':hstack(int(arg[1]),[('csprior','初版'),('cs','新版')],'Compare')

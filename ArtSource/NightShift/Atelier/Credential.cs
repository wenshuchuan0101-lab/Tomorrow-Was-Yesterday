// Original printed artwork used by the office scenery. No games, photos or videos
// are input to this build. Typeset on demand with the editor's bundled CJK font.
using System;
using System.IO;
using System.Drawing;
using System.Drawing.Text;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.Collections.Generic;
class Credential {
    static PrivateFontCollection type=new PrivateFontCollection();
    static Graphics g;
    static FontFamily body;
    static Random rand=new Random(417);
    static Dictionary<int,SolidBrush> ink=new Dictionary<int,SolidBrush>();
    static Color Tone(int value) {return Color.FromArgb(255,(value>>16)&255,(value>>8)&255,value&255);}
    static SolidBrush ColorOf(int value) {
        if(!ink.ContainsKey(value))ink[value]=new SolidBrush(Tone(value));
        return ink[value];
    }
    static void Fill(int value,float x,float y,float w,float h) {g.FillRectangle(ColorOf(value),x,y,w,h);}
    static void Ring(int v,float x,float y,float r,float t) {
        using(Pen p=new Pen(Tone(v),t))g.DrawEllipse(p,x-r,y-r,2*r,2*r);
    }
    static void Disc(int v,float x,float y,float r){g.FillEllipse(ColorOf(v),x-r,y-r,2*r,2*r);}
    static void Rule(int v,float x,float y,float x2,float y2,float d=1){
        using(Pen p=new Pen(Tone(v),d))g.DrawLine(p,x,y,x2,y2);
    }
    static void Ink(string s,float x,float y,float w,float h,int color,bool strong=false){
        using(GraphicsPath path=new GraphicsPath()){
            path.AddString(s,body,0,100,new PointF(0,0),StringFormat.GenericTypographic);
            var b=path.GetBounds();
            using(Matrix m=new Matrix(w/b.Width,0,0,h/b.Height,x-b.X*w/b.Width,y-b.Y*h/b.Height)){
                path.Transform(m);g.FillPath(ColorOf(color),path);
                if(strong)using(Pen p=new Pen(Tone(color),Math.Max(.9f,h*.029f))){p.LineJoin=LineJoin.Round;g.DrawPath(p,path);}
            }
        }
    }
    const int paper=0xfff1d6,biscuit=0xf7d68e,night=0x192743,slate=0x294564,sea=0x1dbaa7,juniper=0x05616c,grape=0x8f5db0,scarlet=0xe95355,yolk=0xffbb45,sky=0x78daef,viridian=0x367c95,peach=0xff9165,plum=0x4f3261,azure=0x2f65a0;
    static void Path(int c,params float[] p){
        PointF[] t=new PointF[p.Length/2];for(int i=0;i<t.Length;i++)t[i]=new PointF(p[i*2],p[i*2+1]);g.FillPolygon(ColorOf(c),t);
    }
    static void Round(int c,int x,int y,int w,int h,int r){
        using(GraphicsPath p=new GraphicsPath()){
            int d=2*r;p.AddArc(x,y,d,d,180,90);p.AddArc(x+w-d,y,d,d,270,90);
            p.AddArc(x+w-d,y+h-d,d,d,0,90);p.AddArc(x,y+h-d,d,d,90,90);
            p.CloseFigure();g.FillPath(ColorOf(c),p);
        }
    }
    static void Tooth(int c,int x,int y,int r){
        Path(c,x-r,y,x-r*.24f,y-r*.24f,x,y-r,x+r*.24f,y-r*.24f,x+r,y,x+r*.24f,y+r*.24f,x,y+r,x-r*.24f,y+r*.24f);
    }
    static void Reach(int x,int y,float size,int v){
        GraphicsState a=g.Save();g.TranslateTransform(x,y);g.ScaleTransform(size,size);
        for(int i=0;i<3;i++)Path(v,-36+i*29,40,-36+i*29,-9-i*14,-17+i*29,-19-i*14,-17+i*29,30);
        g.Restore(a);
    }
    static void Gls(int x,int y,int size,int c){
        Path(c,x-size,y-size*.47f,x-size*.27f,y-size*.34f,x,y,x+size*.3f,y-size*.62f,x+size,y-size*.68f,x+size*.35f,y-size*.42f,x+size*.05f,y+size*.2f,x-size*.44f,y-size*.2f);
    }
    static void Png(string root,string id,int width,int height,Action act){
        using(Bitmap b=new Bitmap(width*2,height*2,PixelFormat.Format24bppRgb))
        using(Graphics stage=Graphics.FromImage(b)){
            g=stage;g.SmoothingMode=SmoothingMode.AntiAlias;g.PixelOffsetMode=PixelOffsetMode.HighQuality;
            g.ScaleTransform(2,2);act();
            using(Bitmap small=new Bitmap(width,height,PixelFormat.Format24bppRgb))using(Graphics g2=Graphics.FromImage(small)){
                g2.InterpolationMode=InterpolationMode.HighQualityBicubic;g2.PixelOffsetMode=PixelOffsetMode.Half;
                g2.DrawImage(b,0,0,width,height);small.Save(System.IO.Path.Combine(root,"T_"+id+".png"),ImageFormat.Png);
            }
        }
    }
    const int Teal=0x00777f,Marine=0x102846,Persimmon=0xe13637,Saffron=0xffb31f,Milk=0xfff6dd,Iron=0x15638b,Soda=0x6bdfcf;
    static int[] Colors={Teal,Iron,Persimmon,0x375577};
    static void Arc(int c,int x,int y,int a,int b,float start,float end,float t){
        using(Pen p=new Pen(Tone(c),t)){p.StartCap=p.EndCap=LineCap.Round;g.DrawArc(p,x-a,y-b,a*2,b*2,start,end);}
    }
    static void Oval(int color,int x,int y,int a,int b){g.FillEllipse(ColorOf(color),x-a,y-b,a*2,b*2);}
    static void Bars(float x,float y,int w,int h,int c){
        for(int i=0;i<w;i+=rand.Next(6,14))Fill(c,x+i,y,rand.Next(2,6),h);
    }
    static void Silhouette(int x,int y,float k,int n,bool face){
        GraphicsState a=g.Save();g.TranslateTransform(x,y);g.ScaleTransform(k,k);
        int trim=n==3?Teal:Marine, skin=face?0xffbb88:trim;
        if(face){
            Disc(Milk,59,-83,110);Gls(-89,-117,32,Teal);
            Gls(108,-83,22,Marine);
            Path(0x373045,-68,167,-124,158,-102,122,-112,6,-98,-40,-83,-72,79,-83,112,-5,97,145,83,171);
        }
        Oval(skin,0,-8,84,106);Disc(skin,0,-52,91);
        Disc(skin,-85,4,18);Disc(skin,85,4,18);Round(skin,-26,72,52,77,14);
        if(face){
            int hair=0x392539;
            Path(hair,-99,24,-108,-48,-85,-117,-21,-156,25,-148,48,-130,87,-119,114,-46,99,28,58,-68,43,-81,4,-46,-46,-17,-24,-40,-49,-29,-78,-23,-85,39);
            Path(0x653941,-97,-56,-66,-109,9,-137,-35,-111,-81,-43);
            Rule(Persimmon,-82,-38,-55,-51,11);
            Rule(Saffron,-82,-34,-55,-47,4);
            for(int i=-1;i<=1;i+=2){
                Arc(hair,i*34,-22,24,13,210,107,6);
                Arc(hair,i*35,8,19,12,205,134,6);
                Oval(0xee8a6b,i*52,24,18,9);
            }
            Path(0xe88659,-4,18,3,35,-11,31);
            Arc(0xae453d,0,41,22,13,22,134,5);
            Path(0xf58255,-24,92,26,92,26,103,5,116,-24,102);
        }
        Path(trim,-158,181,-131,134,-32,109,1,136,37,108,127,132,165,181,165,216,-158,216);
        Path(Milk,-37,102,0,134,34,102,46,129,21,163,0,141,-16,164,-49,126);
        Path(Saffron,-6,139,4,139,13,178,-14,178);
        g.Restore(a);
    }
    static void PrintCard(int n){
        int band=Colors[n],back=n==2?0xeeca97:n==3?0xfbe8bd:0xfff3d9;
        Fill(back,0,0,1024,1536);
        for(int j=0;j<48;j++)Rule(0xeed6aa,0,592+j*22,1024,0+j*22,1.5f);
        Fill(band,0,0,1024,286);
        for(int j=0;j<9;j++)Path(j%2==0?0x235773:0x1e4866,666+j*43,0,709+j*43,0,467+j*43,286,424+j*43,286);
        Round(0x161e41,310,56,403,89,34);
        Round(0x42516b,320,75,382,55,24);
        for(int j=0;j<6;j++)Rule(0x786b71,343,86+j*6,672,86+j*6,2);
        Ink("明 日 实 业    /    人 事 处",73,187,418,62,Milk,true);
        Reach(882,136,1.67f,Saffron);
        string[] levels={"实习通行证","跨部门代办","签字人","本人"};
        string[] status={"实习","代办","晋升","林遥"};
        Ink(levels[n],65,355,levels[n].Length*93,92,band,true);
        Fill(band,65,508,898,6);
        Ink("0"+(n+1).ToString(),807,371,138,82,band);
        Fill(Marine,559,578,388,463);
        Fill(n==3?0x69b8c1:0x9ed8c4,572,592,362,435);
        if(n==2){
            for(int j=0;j<4;j++){Ring(Marine,754,814,72+j*24,j==3?14:4);}
            Fill(Marine,615,810,274,4);Fill(Marine,751,640,6,339);
        }else Silhouette(753,802,1.06f,n,n==3);
        Ink(status[n],69,613,411,187,Marine,true);
        Ink(n==2?"无 姓 名":"0 4 1 7",79,858,409,113,band,true);
        Ink(n==0?"L I N   /   T R A I N E E":n==1?"I N T E R I M":n==2?"S I G N A T O R Y":"Y A O    L I N",74,1022,312,35,Marine);
        Fill(band,65,1113,898,4);
        Bars(81,1192,586,91,Marine);
        Ink("TWY",703,1190,232,87,Marine,true);
        Fill(band,0,1332,1024,204);
        for(int i=-1;i<=1;i+=2){int t=512+328*i;Ring(Saffron,t,1430,55,8);Ring(Milk,t,1430,75,6);}
        Gls(512,1449,107,Milk);
        Fill(Saffron,0,1506,1024,20);
    }
    static void Copy(int i){
        string[] words={"临时通行","从此通过","权限核验","人事异动","逐级上报","本人到场","明日实业","请出示本人","这里需要两个人","晋升通道","原件持有人","离开","先履职","后签字","签收","人事","考勤","转交","一","二","三","四","代办","本人"};
        Fill(0x030303,0,0,512,512);
        Ink(words[i],45,99,422,311,0xffffff,true);
    }
    static void Facade(int t){
        int c=Colors[t%4];
        Fill(c,0,0,512,512);
        Fill(Milk,19,23,474,466);
        Fill(c,19,22,475,102);
        int v=t%5==1?Saffron:Soda;
        Round(v,172,26,172,31,15);
        Ink(t%2==1?"04  17":"08  AM",48,69,197,36,Milk);
        Reach(429,83,.68f,Milk);
        if(t%4==0){
            for(int j=0;j<5;j++){
                Fill(c,48,159+j*54,33,27);
                Fill(c,94,168+j*54,255-j%3*46,12);
            }
            Ink((t*6+31).ToString(),363,161,89,69,c,true);
        }else{
            Ink((t*3+7).ToString("00"),49,192,191,125,c,true);
            Fill(0xa0d9cd,270,155,192,216);
            Silhouette(369,242,.61f,t%4,false);
            Fill(c,51,344,197,8);
        }
        Bars(48,399,320,62,c);
        Fill(c,381,399,68,62);
    }
    static void Main(string[] argv){
        type.AddFontFile(System.IO.Path.GetFullPath(argv[0]));body=type.Families[0];
        Directory.CreateDirectory(argv[1]);
        using(Bitmap atlas=new Bitmap(4096,4096,PixelFormat.Format24bppRgb)){
            using(g=Graphics.FromImage(atlas)){
                g.Clear(Color.White);g.SmoothingMode=SmoothingMode.AntiAlias;
                for(int i=1;i<40;i++){
                    var restore=g.Save();g.TranslateTransform((i%8)*512,(i/8)*512);g.SetClip(new Rectangle(0,0,512,512));
                    if(i<=24)Copy(i-1);
                    else if(i<30||i>=32)Facade(i-24);
                    else if(i==30){for(int j=0;j<60;j++)Fill(j%2==0?0xebdfbd:0xe7cba8,0,j*9,512,2);}
                    else{
                        Fill(Milk,0,0,512,512);Fill(Teal,0,0,512,111);
                        Ink("08",40,142,261,184,Marine,true);Bars(42,376,419,79,Marine);
                        Ink("实习",337,201,127,62,Persimmon,true);
                    }
                    g.Restore(restore);
                }
                for(int i=0;i<4;i++){
                    var restore=g.Save();g.TranslateTransform(i*1024,2560);g.SetClip(new Rectangle(0,0,1024,1536));
                    PrintCard(i);g.Restore(restore);
                }
            }
            atlas.Save(System.IO.Path.Combine(argv[1],"T_Bearer.png"),ImageFormat.Png);
        }
    }
}

// Original printed artwork used by the office scenery. No games, photos or videos
// are input to this build. Typeset on demand with the editor's bundled CJK font.
using System;
using System.IO;
using System.Drawing;
using System.Drawing.Text;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.Collections.Generic;
class Arrival {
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
    static void Face(){
        const int Ivory=0xfff2d8, Gold=0xffbc34, Tomato=0xf24130, Teal=0x08777d, Blue=0x11344e;
        Fill(0xf1dcc0,0,0,1024,1280);
        Fill(Ivory,11,8,1002,1241);
        Fill(Teal,0,0,1024,278);
        // Riser logo. Proportion and placement tie this to the arch on the desk.
        for(int k=0;k<3;k++)Path(k==2?Gold:paper,71+k*53,226,71+k*53,145-k*25,114+k*53,122-k*25,114+k*53,226);
        Ink("明 日 实 业",271,104,435,91,Ivory,true);
        Fill(0x17535c,0,278,1024,12);
        Fill(Gold,0,290,1024,7);
        Fill(0x1d646b,810,0,136,278);
        Ink("T W Y",832,102,91,31,0x6eb9b2);
        Ink("17",830,160,93,60,0xfcdf97);
        for(int i=0;i<72;i++)Rule(0xf6e7cb,625,332+7*i,1009,558+7*i,3);
        for(int i=0;i<13;i++)Rule(0xf2e1be,65+i*9,651,284+i*9,762,2);
        // A photograph has been put over another one, off register.
        var first=g.Save();g.TranslateTransform(660,400);g.RotateTransform(9);
        Round(Tomato,12,0,296,397,13);
        Fill(biscuit,25,17,265,296);
        Ink("04",235,17,44,27,Tomato,true);g.Restore(first);
        Round(Blue,601,418,308,382,11);
        Fill(0x87c7c3,615,434,280,286);
        Disc(0x94d4c7,806,539,78);
        Path(0x519f9c,615,629,731,555,895,673,896,722,615,722);
        Ink("临  时",672,740,173,46,Ivory,true);
        // ID silhouette is deliberately blank so the player can be either sibling.
        Disc(Blue,754,669,87);Fill(Blue,667,665,174,55);
        Path(Ivory,721,634,787,634,754,691);
        Disc(Blue,754,558,66);
        Ink("08",72,387,466,344,Blue,true);
        Fill(Blue,75,780,451,5);
        Ink("实习证",77,839,411,116,Tomato,true);
        Ink("I N T E R N",611,870,300,58,Blue);
        Fill(Blue,76,1002,843,4);
        for(int i=0;i<104;i++){
            int w=i%13==4?6:i%3==1?4:2;
            Fill(Blue,78+i*5,1051,w,104);
        }
        Ink("008",710,1054,199,96,Blue,true);
        Fill(Teal,11,1195,1002,61);
        for(int i=0;i<10;i++)Rule(0xffc03d,716+i*16,1257,767+i*16,1195,8);
    }
    static void Main(string[] argv){
        type.AddFontFile(System.IO.Path.GetFullPath(argv[0]));body=type.Families[0];
        Directory.CreateDirectory(argv[1]);
        Png(argv[1],"Arrival",1024,2048,delegate(){g.ScaleTransform(1,1.6f);Face();});
    }
}
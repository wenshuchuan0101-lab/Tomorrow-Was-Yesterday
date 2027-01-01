// Original printed artwork used by the office scenery. No games, photos or videos
// are input to this build. Typeset on demand with the editor's bundled CJK font.
using System;
using System.IO;
using System.Drawing;
using System.Drawing.Text;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.Collections.Generic;
class Tandem {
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
    const int plumage=0x572d53, plumetail=0x302448, blue0=0x105f86, blue1=0x4dd8e3, inkblue=0x103655;
    static void Swift(int face,int red,int mid,int dark,int deep){
        var hold=g.Save();
        g.TranslateTransform(face>0?269:755,face>0?453:470);g.ScaleTransform(face,1);g.RotateTransform(-16);
        // The top fold shares the same ink as the feather tips on the rig.
        Path(deep,-26,38,-117,-20,-195,-130,-210,-234,-123,-162,-26,-98,19,-11,61,-40,101,-37,127,-21,182,-6,114,9,54,64,14,90,-76,112,-155,229,-146,119,-228,174,-94,47);
        Path(dark,22,28,-75,-17,-173,-120,-210,-234,-86,-143,-10,-102,35,-13);
        Path(red,66,4,-6,-67,-130,-128,-209,-229,-84,-172,-23,-139,33,-80);
        Path(mid,45,-37,-92,-148,-201,-222,-143,-156,-18,-78);
        Path(red,-96,53,-61,79,-155,218,-126,110,-210,165);
        Path(mid,-76,41,26,-14,77,-22,133,-7,79,33,27,58,-41,76,-91,74);
        Path(dark,-3,32,9,-4,41,-41,65,-53,88,-55,115,-42,133,-20,180,-8,106,-4,75,-25,55,0);
        Path(mid,116,-28,138,-21,173,-9,121,-16);
        Path(paper,1,42,55,9,72,-20,109,-5,118,-3,65,55,-44,85,-104,103);
        Path(red,14,17,-73,11,-174,-24,-247,-111,-139,-44,24,-17,53,0,-1,27);
        Path(mid,15,10,-124,-24,-220,-92,-123,-41,-5,-14);
        for(int j=0;j<3;j++)Path(paper,-56-j*29,-72-j*21,-66-j*29,-105-j*22,-96-j*29,-132-j*20,-75-j*29,-101-j*22);
        Disc(paper,94,-32,8);Disc(deep,98,-34,4);
        g.Restore(hold);
    }
    static void Work(){
        const int l=0xc44c42,r=0x117980,sunwhite=0xfff6cb;
        Fill(0xffc071,0,0,512,1024);Fill(0x86daca,512,0,512,1024);
        for(int j=0;j<2;j++){
            int c=j==0?l:r,b=j==0?plumage:inkblue;
            int x=j*512;
            Fill(c,x,0,512,116);Fill(b,x,0,512,27);
            Ink(j==0?"东  堤":"06:17",x+96,43,317,55,paper,true);
            Fill(b,x,883,512,141);
            Ink(j==0?"0  4  1  7":"两 人 同 行",x+97,923,318,37,sunwhite,true);
            for(int i=0;i<9;i++){
                float py=303+i*28;
                Path(j==0?0xffde92:0xbbeeda,512,444,1024*j,py-84,1024*j,py-69);
            }
        }
        for(int j=0;j<4;j++){
            int[] lit={0xffcf7a,0xffdb89,0xffe499,0xfff5cf};
            Disc(lit[j],512,467,220-j*21);
        }
        for(int j=0;j<3;j++){
            int[] waters={0x42b7bf,0x1f829a,0x22537b};
            int y=692+j*68;
            Fill(waters[j],0,y,1024,883-y);
            for(int k=0;k<6;k++){
                int x=k*210-62*j;
                Path(waters[j],x,y,x+147,y-41-j*6,x+106,y-19,x+154,y-26,x+232,y,x+161,y+35,x+30,y+42);
                Path(0xffe7ab,x,y,x+147,y-41-j*6,x+111,y-36,x+24,y+4);
            }
        }
        for(int i=0;i<39;i++){
            int y=699+rand.Next(169),w=rand.Next(22,95),x=512+rand.Next(-88,88);
            Round(i%2==0?sunwhite:biscuit,x-w/2,y,w,3+rand.Next(4),1);
        }
        for(int i=0;i<28;i++){
            int x=rand.Next(78,932),y=rand.Next(154,631);
            Tooth(i%4==0?0xffff84:paper,x,y,rand.Next(5,26));
        }
        Swift(1,0xe73839,0xff8a44,plumage,plumetail);
        Path(0xffc071,42,300,103,310,89,335,117,350,45,354);
        Swift(-1,0x08718d,0x32daca,inkblue,0x172145);
        for(int i=0;i<21;i++){
            for(int j=0;j<2;j++){
                int x=21+j*982,y=i*50+15;
                Disc(j==0?plumage:inkblue,x,y,10);Disc(biscuit,x,y+3,6);
            }
        }
        Rule(paper,49,0,49,1024,6);Rule(paper,974,0,974,1024,6);
        for(int j=0;j<29;j++)Fill(0xcd715a,508,j*36,8,14);
        for(int j=0;j<4;j++)Rule(yolk,52,986+j*7,972,986+j*7,4);
    }
    static void Main(string[] argv) {
        type.AddFontFile(System.IO.Path.GetFullPath(argv[0]));body=type.Families[0];
        Png(argv[1],"Tandem",1024,1024,Work);
    }
}

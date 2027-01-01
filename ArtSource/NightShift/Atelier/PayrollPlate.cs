// Original printed artwork used by the office scenery. No games, photos or videos
// are input to this build. Typeset on demand with the editor's bundled CJK font.
using System;
using System.IO;
using System.Drawing;
using System.Drawing.Text;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.Collections.Generic;
class PayrollPlate {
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

    static int[] banner={juniper,0xb54642,0x414875,0x236584};
    static string[] persons={"林遥","小满","严闻","余华"};
    static string[] stub={"0417","0926","0163","0721"};
    static int[] hair={0x241f48,0x852f32,0x24293d,0x574553};
    static void Oval(int col,float x,float y,float a,float b){g.FillEllipse(ColorOf(col),x-a,y-b,a*2,b*2);}
    static void Arc(int c,int x,int y,int a,int b,float start,float end,float t){
        using(Pen p=new Pen(Tone(c),t)){
            p.StartCap=p.EndCap=LineCap.Round;g.DrawArc(p,x-a,y-b,2*a,2*b,start,end);
        }
    }
    static void Stripe(int bl,int cl){
        g.SetClip(new Rectangle(0,0,512,512));Fill(bl,0,0,512,512);
        for(int i=-512;i<=512;i+=28)Rule(cl,i,0,i+512,512,4);
    }
    static void Stamp(int x,int y,int n,bool processing,bool animate){
        GraphicsState old=g.Save();
        g.TranslateTransform(x,y);
        int shade=banner[n],lockC=hair[n],rim=n==1?0xb84634:n==3?0x826268:0x403864;
        Stripe(0xffedc8,0xeed7b4);
        Round(0xfff7df,26,24,460,464,21);
        Fill(shade,36,34,440,76);
        Ink(processing?"经 办":"复 核",62,49,121,49,paper,true);
        for(int i=0;i<9;i++)Fill(biscuit,273+i*21,53,8+(i*5)%8,39);
        // Staff likenesses. The open eyes move first, then a smile is printed.
        int[] cream={0xffcc91,0xffb37e,0xec9c68,0xf29e65};
        int skin=cream[n];
        g.TranslateTransform(256,245);g.ScaleTransform(.94f,.928f);
        Disc(n==0?0x99dfcc:n==1?biscuit:n==2?0xb6c5da:0x88bfc4,0,4,133);
        for(int i=-1;i<=1;i+=2){
            Tooth(shade,i*158,-48+i*21,11);
            Rule(shade,158*i,45,204*i,45,4);Rule(shade,158*i,56,196*i,56,3);
        }
        bool men=n==2, bun=n==1, mother=n==3;
        if(bun||mother){
            Disc(lockC,bun?41:69,-105,bun?54:42);Oval(rim,40,-137,27,11);
            Rule(yolk,bun?4:32,-101,bun?62:90,-73,12);
        }
        if(n==0){Oval(lockC,3,-17,100,114);Oval(lockC,-58,83,34,61);}
        Oval(lockC,0,-40,men?100:95,men?97:89);
        Oval(0xc0755d,0,30,84,73);Fill(0xc0755d,-32,61,64,54);
        Oval(skin,0,-4,87,97);
        for(int i=-1;i<=1;i+=2){
            Disc(0xef9561,i*86,9,17);Disc(0xcb6646,i*89,9,8);
            if(!men)Oval(0xf79569,i*57,35,22,12);
            float bx=i*36;
            Rule(lockC,bx-17,men?-25-i*5:-24,bx+17,men?-25+i*5:-26,men?9:6);
            if(!animate || n==0){
                Oval(paper,bx,6,21,13);
                Oval(lockC,bx+(processing?6:-6),5,10,13);
                Disc(paper,bx+(processing?8:-4),0,3);
                Arc(lockC,(int)bx,5,21,13,189,163,5);
            } else if(!men)Arc(lockC,(int)bx,14,15,12,199,142,6);
            else Rule(lockC,bx-17,6,bx+15,6,5);
            if(men||mother){
                Ring(shade,i*39,7,28,6);
                Rule(shade,66*i,6,i*78,3,5);
            }
            if(mother){Rule(rim,65*i,32,77*i,35,3);Rule(rim,69*i,26,78*i,28,2);}
        }
        if(men||mother)Rule(shade,-10,4,10,4,6);
        Path(0xd27a52,-2,13,-12,37,10,35);
        if(men){Rule(lockC,-17,59,17,56,6);Path(lockC,-57,-51,-104,-96,-33,-87,-12,-129,102,-144,85,-72,69,-43,25,-81);}
        else{
            Arc(0x8b4540,0,42,animate?31:24,animate?21:17,22,133,6);
            Path(lockC,-96,-36,-72,-85,8,-117,61,-86,16,-53,11,-86,-20,-52,-54,-38,-89,-11);
            Path(lockC,17,-98,63,-104,94,-39,82,-16,36,-49);
            if(!mother)Rule(yolk,70,-56,96,-76,8);
            if(!bun){Path(lockC,-96,-40,-80,-13,-76,94,-101,67);Path(lockC,96,-40,80,-13,72,86,99,59);}
            if(n==0)Rule(scarlet,69,-54,90,-69,3);
        }
        Path(shade,-121,136,-113,109,-45,83,0,109,44,83,113,109,122,136);
        Path(paper,-38,85,0,109,34,84,24,117,0,131,-23,116);
        if(men)Path(scarlet,-12,108,13,108,5,119,13,137,-11,137,-5,119);
        if(mother)Path(sky,-69,96,-60,119,65,119,72,96,80,135,-80,135);
        g.Restore(old);
        old=g.Save();g.TranslateTransform(x,y);
        Fill(shade,34,372,444,5);
        Ink(persons[n],58,398,144,67,shade,true);
        Ink(stub[n],261,406,191,50,plum,true);
        for(int i=0;i<5;i++){Disc(0x221c39,14,68+i*94,8);Disc(0x221c39,498,68+i*94,8);}
        g.Restore(old);
    }
    static void Cover(int k){
        g.SetClip(new Rectangle(0,0,256,256));int[] colors={0x1b7193,0x8c3d6a,0x743960,0x154b5f,0x1a7891,0x234362,0x572757,0x964230};
        string[] label={"财务处","资料科","副主任","值班员","专  员","复  核","人事办","本  人"};
        int baseC=colors[k];
        Fill(baseC,0,0,256,256);
        for(int i=7;i<256;i+=19)Rule(0x753e58,i-40,255,i+186,0,1);
        Round(paper,12,13,232,231,9);Round(baseC,19,21,218,215,6);
        Rule(biscuit,33,60,222,60,3);
        Ink("职 务 代 签",54,30,145,20,biscuit);
        Ink(label[k],39,86,175,56,paper,true);
        for(int i=0;i<15;i++)Fill(paper,40+i*12,169,5+i%3,21+(i%4)*4);
        Path(scarlet,0,123,27,156,70,157,102,193,103,256,0,256);
        Path(biscuit,0,181,69,181,73,255);
        Path(paper,0,181,66,180,52,203);
        Path(paper,74,172,74,140,94,157);
        Tooth(yolk,200,69,12);
        Rule(yolk,143,219,210,219,4);
    }
    static void Header(int n){
        string[] label={"采购小票","调档申请","接替夜班","保洁补贴","晋升任命","退回原件","经办批准","本人复核"};
        int[] cols={0x9c3341,0x153852,0x8b3155,0x6b457c,0x8c3347,0xab2b45,0x116568,0x2c2357};
        int bg=cols[n];
        Fill(bg,0,0,512,128);
        Rule(biscuit,29,12,483,12,3);Rule(biscuit,29,115,483,115,3);
        Disc(biscuit,73,64,39);Disc(bg,73,64,31);Ring(paper,73,64,22,3);
        Tooth(paper,73,64,14);
        Ink(label[n],133,33,226,62,paper,true);
        Ink(n<5?("0"+(n+1)):"原",396,38,65,52,yolk,true);
    }

    static void Face(int id){
        int bg=id==0?0x197168:id==1?0x613e60:id==2?0x762f46:0x642f46;
        int fg=id==0?0x96ffe0:yolk;
        Fill(0x332639,0,0,256,256);
        Disc(bg,128,128,126);Ring(fg,128,128,119,6);Ring(fg,128,128,109,2);
        for(int i=0;i<32;i++){
            double t=i*Math.PI/16.0;
            float x=(float)Math.Cos(t),y=(float)Math.Sin(t);
            Rule(fg,128+x*106,128+y*106,128+x*(i%4==0?87:98),128+y*(i%4==0?87:98),i%4==0?7:3);
        }
        Path(fg,108,24,148,24,128,49);
        Ink(id.ToString(),94,64,68,98,paper,true);
        for(int i=0;i<3;i++){
            if(i<id)Disc(0xff9461,102+26*i,189,10);
            Ring(fg,102+26*i,189,10,3);
        }
        if(id==0)Rule(fg,94,183,164,183,6);
    }
    static void Staff(int k){
        int bg=k==0?juniper:k==1?0x9b3245:k==2?0xb86736:plum;
        string[] p={"替 班","复 核","转 正","定 额"};
        Fill(paper,0,0,256,256);
        Round(bg,6,8,244,243,11);Fill(paper,16,82,224,154);
        Ink(p[k],51,25,154,42,paper,true);
        Ink("0417",48,101,165,58,bg,true);
        for(int i=0;i<22;i++)Fill(bg,43+i*8,177,3+i%4,40);
    }
    static void Valve(int k){
        int col=k==0?0x21706c:k==1?0x723263:k==2?0xbc5231:0x38273e;
        Fill(col,0,0,256,256);
        Ring(biscuit,128,128,116,7);
        Ring(paper,128,128,105,2);
        Ink(k==3?"退":(k+1).ToString(),90,55,76,114,paper,true);
        for(int i=0;i<=k;i++)Disc(yolk,128+22*i-11*k,192,8);
    }
    static void Back(){
        Stripe(biscuit,0xf9e4af);
        for(int i=0;i<4;i++)for(int j=0;j<4;j++){
            Ring(0xd69868,65+128*i,65+128*j,35,3);
            Gls(65+128*i,65+128*j,30,0xd69868);
        }
    }
    static void Main(string[] args){
        type.AddFontFile(args[0]);body=type.Families[0];
        Png(args[1],"PayrollPlate",2048,2048,delegate{
            Fill(0x281d3f,0,0,2048,2048);
            for(int i=0;i<8;i++)Stamp((i%4)*512,(i/4)*512,i%4,i%4!=2&&i!=4,i>=4);
            for(int i=0;i<8;i++){
                GraphicsState a=g.Save();g.TranslateTransform((i/4)*512,1024+(i%4)*128);Header(i);g.Restore(a);
            }
            for(int i=0;i<8;i++){
                GraphicsState a=g.Save();g.TranslateTransform(1024+(i%4)*256,1024+(i/4)*256);Cover(i);g.Restore(a);
            }
            for(int j=0;j<3;j++)for(int i=0;i<4;i++){
                GraphicsState a=g.Save();g.TranslateTransform(j*512+(i%2)*256,1536+(i/2)*256);
                if(j==0)Face(i);if(j==1)Staff(i);if(j==2)Valve(i);
                g.Restore(a);
            }
            g.TranslateTransform(1536,1536);Back();
        });
    }
}

// Original printed artwork used by the office scenery. No games, photos or videos
// are input to this build. Typeset on demand with the editor's bundled CJK font.
using System;
using System.IO;
using System.Drawing;
using System.Drawing.Text;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.Collections.Generic;
class Deputy {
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
    const int rust=0xb74251,purple=0x42304e,salt=0xc2e6d8,shade=0x273752,wine=0x69233e;
    static void Ticket(){
        Fill(paper,0,0,1024,448);
        Fill(viridian,0,0,1024,74);
        Fill(sky,0,74,832,170);
        Disc(yolk,375,232,139);Disc(paper,376,214,98);
        Fill(viridian,0,240,830,210);
        for(int i=0;i<8;i++){int x=234+i*11;Rule(salt,x,253+i*13,728-24*i,253+i*13,5);Rule(paper,337+rand.Next(-27,28),260+i*13,411+rand.Next(-9,57),260+i*13,5);}
        Path(juniper,0,139,91,166,175,218,255,252,0,249);Path(juniper,827,177,752,211,613,252,837,253);
        Rule(salt,182,209,224,120,16);Rule(rust,188,193,233,113,6);Gls(568,170,59,night);Gls(670,121,29,viridian);
        Fill(night,0,391,855,57);
        Ink("东  堤  支  线",35,15,246,41,paper,true);Ink("E A S T   P I E R",579,20,210,27,paper);
        Ink("东堤站",482,268,302,97,paper,true);
        Ink("T W Y    /    0 4 1 7   B",29,401,274,27,paper);
        Ink("留给晚到的人",548,398,241,35,paper);
        Fill(biscuit,833,0,191,448);
        Ink("06",859,35,120,78,night,true);Ink("17",859,129,120,78,night,true);
        Ink("二人票",854,265,142,46,rust,true);
        for(int j=0;j<24;j++)Fill(night,849+j*6,344,1+rand.Next(3),65);
        for(int j=0;j<15;j++)Disc(night,833,10+30*j,5);
    }
    static void Form(){
        GraphicsState keep=g.Save();g.TranslateTransform(1024,0);
        Fill(0xffe9c5,0,0,1024,592);Fill(0xe9b99f,0,0,20,592);Fill(0xe9b99f,1004,0,20,592);
        for(int j=0;j<14;j++){Disc(wine,10,20+j*42,5);Disc(wine,1014,20+j*42,5);}
        Ink("工作交接记录",44,43,431,70,wine,true);
        Ink("职务代理    /    0417",667,54,309,42,purple);
        for(int j=0;j<2;j++)Rule(rust,48,124+j*9,974,124+j*9,4);
        Ink("原件",69,169,126,49,purple,true);
        Ink("当班人",256,169,153,48,purple);
        Ink("签字人",446,169,152,48,purple);
        Ink("待核对",770,168,151,48,purple);
        for(int j=0;j<4;j++){Rule(rust,59,243+j*68,963,243+j*68,2);Rule(rust,59+j*184,159,59+j*184,448,2);}
        for(int j=0;j<3;j++){
            Ink("Nº   0"+(69+j),79,249+j*68,124,45,slate);
            Ink("04"+(15+j),271,249+j*68,112,43,slate);
            Ink(j==2?"缺席":"待办",473,252+j*68,117,41,rust);
        }
        Ink("接收全部未完事项",63,488,378,48,purple,true);
        Ink("签名",612,478,79,39,purple);Rule(plum,708,526,965,526,2);
        g.Restore(keep);
    }
    static void Chit(int i){
        GraphicsState t=g.Save();g.TranslateTransform(i*256,1024);
        bool lead=i>=2&&i<6;
        int fill=lead?paper:(i%2==0?salt:biscuit),fg=lead?wine:shade;
        Fill(fill,0,0,256,1024);Fill(fg,0,0,256,89);
        Ink("T W Y",32,21,127,35,fill,true);Reach(206,40,.6f,fill);
        for(int k=0;k<2;k++){int at=k==0?13:243;Rule(fg,at,76,at,1024,2);for(int j=0;j<16;j++)Disc(fg,at,105+59*j,7);}
        for(int j=0;j<25;j++)Fill(fg,34+j*7,109,1+rand.Next(4),64);
        Ink("工位",46,201,67,33,fg);Ink("0"+(i+1),135,193,70,48,rust,true);Rule(fg,31,265,227,265,3);
        for(int j=0;j<3;j++){
            Ink((j+11).ToString()+" ∶ "+(37+i*2),34,284+73*j,116,38,fg);
            Rule(fg,32,335+j*73,221,335+j*73,1.8f);
            Rule(rust,173,301+j*73,181,319+j*73,5); Rule(rust,180,319+j*73,211,283+j*73,5);
        }
        Round(lead?wine:slate,25,521,205,246,12);
        if(lead)Ink(("代签窗口").Substring(i-2,1),43,554,167,170,fill,true);
        else{
            GraphicsState compass=g.Save();
            g.TranslateTransform(128,646);if(i>5)g.RotateTransform(180);
            Path(fill,-70,-58,18,-58,73,0,18,58,-70,58,-11,0);g.Restore(compass);
        }
        Ink("转  交",53,806,143,49,fg,true);
        Ink("04 17",41,887,171,72,rust,true);
        for(int j=0;j<12;j++)Fill(fg,29+j*17,993,10,5);g.Restore(t);
    }
    static void Main(string[] argv){
        type.AddFontFile(System.IO.Path.GetFullPath(argv[0]));body=type.Families[0];
        Png(argv[1],"Deputy",2048,2048,delegate(){
            Fill(purple,0,0,2048,2048);Ticket();Form();
            Fill(wine,0,448,1024,190);
            Reach(87,544,1.4f,biscuit);Ink("签  字  人",178,487,385,102,paper,true);Ink("0417",681,496,273,83,biscuit);
            Fill(0x144853,0,638,1024,194);Ink("离  岗  登  记",72,680,410,95,paper,true);Ink("仅限本人",669,696,259,64,sky,true);
            Fill(0x42264c,0,832,1024,192);Ink("领取工单",86,878,393,91,paper,true);Ink("INCOMING",650,894,284,55,peach,true);
            Fill(0x622238,1024,592,1024,432);
            Disc(paper,1240,808,201);Ring(rust,1240,808,186,12);Ring(rust,1240,808,165,4);
            Ink("代签",1104,743,270,120,rust,true);Ink("T  W  Y",1180,684,124,37,wine);
            Ink("0 4 1 7",1181,887,122,37,wine,true);
            Fill(biscuit,1456,592,592,432);Fill(slate,1456,592,592,87);Ink("当日事   /   当日毕",1505,615,477,43,paper,true);
            Ink("今日已结",1516,724,437,95,plum,true);
            Ink("明日继续",1516,854,437,95,wine,true);
            for(int i=0;i<8;i++)Chit(i);
        });
    }
}

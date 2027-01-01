// Original printed artwork used by the office scenery. No games, photos or videos
// are input to this build. Typeset on demand with the editor's bundled CJK font.
using System;
using System.IO;
using System.Drawing;
using System.Drawing.Text;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.Collections.Generic;
class CometPrint {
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
    const int plum0=0x652f54,berry=0xbe354b,ice=0xabdfdd,petal=0xf8b4b7;
    static int[] Dye={0xb76065,0xcb8c39,0x41868f},light={0xf0dad0,0xfbf1d7,0xd2e3e2},deep={0x784455,0x825037,0x354861};
    static void Stack(int x,int y,float s,int j,int c=night){
        GraphicsState v=g.Save();g.TranslateTransform(x,y);g.ScaleTransform(s,s);
        for(int i=0;i<3;i++){
            int yy=46-i*23;
            Path(c,-105,yy-23,-22,yy-69,101,yy-24,14,yy+25);
            Path(i==2?paper:Dye[j],-95,yy-23,-21,yy-61,90,yy-24,14,yy+16);
        }
        g.Restore(v);
    }
    static void Slip(int i){
        GraphicsState k=g.Save();g.TranslateTransform(i*512,0);
        int stock=light[i],s=Dye[i],b=deep[i];
        Fill(stock,0,0,512,1024);
        for(int side=0;side<2;side++){
            Fill(s,side*482,0,30,1024);
            for(int j=0;j<22;j++)Disc(night,side*482+15,24+j*46,8.6f);
        }
        for(int lane=0;lane<2;lane++){
            GraphicsState h=g.Save();g.TranslateTransform(0,lane*512);
            for(int j=0;j<21;j++)Fill(b,40+j*21,505,11,4);
            Fill(b,32,0,448,61);
            Ink("0"+(i+1),49,10,48,42,stock,true);
            Ink(new[]{"责 任 联","留 底 联","考 勤 联"}[i],133,10,151,40,stock,true);
            Reach(435,30,.48f,stock);
            Ink("0 4 1 7",65,97,275,85,b,true);
            Stack(399,141,.60f,i,b);
            if(lane==0) Ink(new[]{"全部接手","本人办理","一式三份"}[i],61,219,215,48,b,true);
            for(int m=0;m<3;m++){Rule(b,62,313+m*53,449,313+m*53,2);Ink(m==0?"日期":m==1?"岗位":"接收",68,325+m*53,64,29,b,true);}
            Ink("0 4   /   1 8",179,324,126,30,b,true);
            Ink(lane==0?"0 8":"0 7",192,376,57,29,b,true);
            Ink(lane==1?"自动转存":"自动复制",188,430,127,31,b,true);
            Ring(s,385,385,64,7);Ring(s,385,385,52,2);Ink("复",355,354,60,60,s,true);
            Rule(s,321,241,444,241,3);
            g.Restore(h);
        }
        g.Restore(k);
    }
    static void Sheet(){
        GraphicsState save=g.Save();g.TranslateTransform(1536,0);
        Fill(paper,0,0,512,1024);
        for(int i=0;i<2;i++){
            GraphicsState h=g.Save();g.TranslateTransform(0,512*i);
            Fill(i==1?juniper:berry,0,0,512,79);Ink(i==1?"档案留底":"临时工单",32,13,242,52,paper,true);Reach(451,40,.76f,paper);
            Ink(i==1?"补签单":"还差一份",38,115,261,61,night,true);Ink("0 8",359,111,97,68,scarlet,true);
            for(int j=0;j<5;j++){
                Rule(slate,35,212+j*55,471,212+j*55,1.7f);
                for(int m=0;m<5;m++)Fill(j%3!=0?viridian:slate,43+82*m,229+55*j,34+rand.Next(35),11);
            }
            Ring(berry,387,384,73,8);Ink(i==1?"准":"复",347,345,80,79,berry,true);
            g.Restore(h);
        }
        g.Restore(save);
    }
    static void Way(int j){
        var save=g.Save();g.TranslateTransform(j%2*1024,1024+j/2*256);
        int h=new[]{plum0,azure,juniper,0xb65238}[j];
        int c=new[]{peach,sky,sea,yolk}[j];
        Fill(h,0,0,1024,256);Fill(c,0,0,234,256);
        Ink("0"+new[]{1,2,3,5}[j],40,47,145,152,h,true);
        Ink(new[]{"主管室","洗手间","打印室","会议室"}[j],293,37,345,105,paper,true);
        Ink(new[]{"D I R E C T O R","R E S T R O O M","P R I N T","M E E T I N G"}[j],298,175,j!=2?274:171,37,c,true);
        Rule(c,705,41,705,215,3);
        if(j==0){
            Ring(biscuit,866,130,75,4);Reach(865,120,1.3f,paper);Path(c,860,199,870,199,889,228,841,228);
        }else if(j==1){
            for(int a=0;a<2;a++){int u=804+116*a;Disc(paper,u,63,21);Round(paper,u-29,95,58,73,16);Round(paper,u-14,146,28,67,9);}
        }else if(j==2){
            Stack(866,146,.96f,2);
        }else{
            Round(paper,762,52,207,128,31);Path(paper,789,172,795,219,842,174);
            for(int i=0;i<3;i++)Disc(h,813+53*i,115,12);
        }
        g.Restore(save);
    }
    static void Buttons(){
        var v=g.Save();g.TranslateTransform(0,1536);
        for(int j=0;j<3;j++){
            Fill(j==1?juniper:j==0?night:berry,j*512,0,512,185);
            Ink(new[]{"重印原件","正在复写","已分三联"}[j],25+512*j,33,273,66,paper,true);
            Ink("0 4 1 7",26+512*j,119,135,39,ice,true);
            Ink("×0"+(j==0?1:3),339+512*j,55,136,93,biscuit,true);
            Fill(light[j],512*j,186,512,134);
            Ink(new[]{"责   任","留   底","考   勤"}[j],43+512*j,209,252,81,deep[j],true);
            Ink("0"+(j+1),348+512*j,209,115,80,Dye[j],true);
        }
        Fill(night,1536,0,512,319);
        Ink("03",1573,49,199,197,sea,true);Stack(1911,192,.95f,1);
        // The quiet lead-in and tail of a roll. Leave a generous bleed for the
        // trilinear sampler so adjacent pages never flash across the drum.
        for(int i=0;i<3;i++){
            int x=i*512;
            Fill(light[i],x,320,512,192);
            for(int side=0;side<2;side++){
                int t=x+205+side*96;
                Fill(Dye[i],t,320,7,192);
                for(int j=0;j<12;j++)Disc(deep[i],t+3.5f,333+15*j,1.8f);
            }
            for(int j=0;j<10;j++)Fill(0xb7a698,x+216+j*8,505,3,1);
            for(int j=0;j<5;j++)Fill(new[]{0xe1c7bc,0xe9dbc1,0xbad0d1}[i],x+221,364+j*19,70,1);
        }
        g.Restore(v);
    }
    static void Main(string[] argv) {
        type.AddFontFile(System.IO.Path.GetFullPath(argv[0]));body=type.Families[0];
        Png(argv[1],"Comet",2048,2048,delegate(){
            Fill(night,0,0,2048,2048);for(int j=0;j<3;j++)Slip(j);Sheet();
            for(int j=0;j<4;j++)Way(j);Buttons();
        });
    }
}

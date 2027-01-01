// Original printed artwork used by the office scenery. No games, photos or videos
// are input to this build. Typeset on demand with the editor's bundled CJK font.
using System;
using System.IO;
using System.Drawing;
using System.Drawing.Text;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.Collections.Generic;
class NoSignal {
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

    const int cloud=0xffe9bf, lilac=0x72658a, pearl=0xf8eed4, ice=0xafdbda, glass=0x133043, ruby=0xed674b;
    static void Swallow(int x,int y,float k,int fill,int lower){
        GraphicsState state=g.Save();
        g.TranslateTransform(x,y);g.ScaleTransform(k,k);g.RotateTransform(-8);
        Path(fill,-88,-5,-24,-1,-48,-62,6,-26,30,-4,65,-22,91,-17,62,-7,27,23,-28,17,-57,26,-33,10);
        Path(lower,-24,-1,28,13,-21,47,-3,15,-67,9);
        Path(fill,-24,-1,38,-3,3,19,-8,7);
        Path(lower,-48,-62,12,-14,-25,-12);
        g.Restore(state);
    }
    static void Receiver(int x,int y,int colour,bool low){
        GraphicsState saved=g.Save();
        g.TranslateTransform(x,y);g.RotateTransform(low?37:-4);
        using(Pen p=new Pen(Tone(colour),10)){
            p.StartCap=LineCap.Round;p.EndCap=LineCap.Round;
            g.DrawBezier(p,-30,-26,-28,-2,-10,25,27,30);
        }
        Round(colour,-38,-31,21,26,6);Round(colour,9,15,27,21,6);
        g.Restore(saved);
    }
    static void Message(int j){
        GraphicsState save=g.Save();
        g.TranslateTransform(512*j,0);
        using(var sky0=new LinearGradientBrush(new Rectangle(0,0,512,1024),Tone(0x1e485e),Tone(j==3?0x444462:0x183349),90f)){
            g.FillRectangle(sky0,0,0,512,1024);
        }
        // A picture of the planned outing, folded into the little contact icon.
        Disc(0x32687b,256,317,140);
        Disc(pearl,256,317,119);
        Disc(0xf9ac5b,302,282,60);
        using(var clipping=new GraphicsPath()){
            GraphicsState save1=g.Save();
            clipping.AddEllipse(137,198,238,238);
            g.SetClip(clipping);
            Path(0x75bec2,104,346,174,321,282,355,383,328,389,500,104,484);
            Path(0x1e8791,91,356,225,364,396,335,422,454,85,459);
            Path(0x27526a,103,364,236,407,391,357,414,454,104,482);
            for(int i=0;i<4;i++)Rule(0xffdc92,277+i*2,340+10*i,322-i*5,338+11*i,4);
            Swallow(201,291,.51f,0x24304b,0xa04652);
            Swallow(277,325,.42f,0x354869,0x357b8b);
            g.Restore(save1);
        }
        Ring(ice,256,317,121,3);
        if(j==1||j==2)Ring(j==2?0xb5d8c5:0x568d95,256,317,j==2?164:151,j==2?5:3);
        Ink("06:17",48,45,85,25,cloud,true);
        for(int i=0;i<4;i++)Fill(ice,379+8*i,65-6*i,5,6+6*i);
        Round(ice,422,48,42,21,4);Fill(glass,425,51,36,15);Fill(ice,426,52,29,13);Round(ice,464,53,4,11,2);
        Ink("姐姐",187,498,138,59,pearl,true);
        if(j==0||j==3){
            Ink("上次通话",99,672,130,30,ice);
            Ink("17 天前",269,671,140,32,cloud,true);
        }
        if(j==3)Ink("无人接听",163,601,186,39,0xffb179,true);
        if(j==1||j==2){
            Ink("呼叫中",187,603,130,37,ice);
            for(int i=0;i<3;i++)Disc(i==j-1?biscuit:ice,338+14*i,636,4);
        }
        // The right-hand receiver is exactly under the thumb pad.
        Disc(j==1||j==2?ruby:0x197f79,348,822,63);
        Receiver(348,822,pearl,j==1||j==2);
        Ring(0x52818a,164,822,60,3);
        Round(ice,133,796,62,45,13);Path(ice,151,836,151,857,169,839);
        for(int i=0;i<3;i++)Disc(slate,148+16*i,818,4.2f);
        Round(pearl,184,982,144,6,3);
        g.Restore(save);
    }
    static void Main(string[] argv){
        type.AddFontFile(System.IO.Path.GetFullPath(argv[0]));body=type.Families[0];
        Png(argv[1],"NoSignal",2048,1024,delegate(){
            for(int j=0;j<4;j++)Message(j);
        });
    }
}
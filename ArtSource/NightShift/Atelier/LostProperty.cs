// Original printed artwork used by the office scenery. No games, photos or videos
// are input to this build. Typeset on demand with the editor's bundled CJK font.
using System;
using System.IO;
using System.Drawing;
using System.Drawing.Text;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.Collections.Generic;
class LostProperty {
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
    const int navy=0x173754, crimson=0xd52e42, jade=0x007c7d, gold=0xf8b441, cloud=0xfffaee;
    static void Shape(int c,params int[] xy){
        Point[] p=new Point[xy.Length/2];for(int i=0;i<p.Length;i++)p[i]=new Point(xy[i*2],xy[i*2+1]);
        g.FillPolygon(ColorOf(c),p);
    }
    static void Egg(int c,int x,int y,int a,int b){g.FillEllipse(ColorOf(c),x-a,y-b,2*a,2*b);}
    static void Portrait(int i){
        GraphicsState s=g.Save();g.TranslateTransform(184,294);
        const int hair=0x241f3e,skin=0xffc394,cherry=0xb44338;
        int tint=new int[]{0xffcf72,0x93e1d7,0xf8a986}[i];
        Fill(tint,-132,-138,264,276);Disc(cloud,-55,-65,34);Disc(cloud,26,23,75);
        g.SetClip(new Rectangle(-132,-138,264,276));
        Egg(hair,-18,-35,87,109);
        Egg(hair,-80,57,39,76);
        Egg(hair,59,45,24,52);
        Egg(0x30335a,0,145,109,72);
        Shape(0xffefd3,-51,80,48,80,0,164);
        Fill(0xe79573,-24,45,45,49);
        Egg(skin,0,88,24,16);
        Egg(skin,0,-12,71,88);
        Disc(0xee9c72,-67,3,12);Disc(0xee9c72,67,3,12);
        Egg(0xff957e,-42,21,14,7);Egg(0xff957e,42,21,14,7);
        for(int n=-1;n<=1;n+=2){
            Egg(hair,30*n,-3,7,12);Disc(cloud,29*n,-6,2.8f);
            Rule(hair,19*n,-23,43*n,-25,6);
        }
        g.FillPie(ColorOf(cherry),-19,30,38,20,0,180);
        if(i==2)Fill(skin,-20,34,40,20);
        Shape(hair,-78,19,-90,-49,-52,-93,34,-99,70,-64,80,-1,22,-54,-23,-23,-15,-44,-57,-20);
        Shape(0x463553,-76,-19,-56,-85,-1,-97,-30,-83);
        if(i<2){Disc(0xffffff,69,-47,12);Disc(gold,79,-52,9);}
        if(i==2){Disc(gold,72,10,7);Disc(gold,-72,10,7);}
        Shape(0xfff3d3,-44,63,-13,95,-42,113,-55,88);
        Shape(0xfff3d3,44,63,13,95,42,113,55,88);
        g.Restore(s);
    }
    static void Plastic(int i){
        g.ResetTransform();g.TranslateTransform(0,512*i);
        int c=new int[]{0x1874a4,jade,crimson,0xdd692b}[i];
        Fill(cloud,0,0,1024,512);
        Fill(c,0,0,1024,111);Fill(c,0,469,1024,43);
        if(i<3){
            Ink("第 08 席",48,38,188,43,cloud,true);
            Ink("通行凭证    0"+(i+1),669,37,297,44,cloud,true);
            Portrait(i);
            Ink("林 遥",369,151,177,71,navy,true);
            Ink("0417",679,143,269,90,c,true);
            Rule(c,367,261,961,261,5);
            Ink(new string[]{"实 习","临时代班","复核代理"}[i],369,292,i==0?176:300,65,navy,true);
            Ink(new string[]{"协助整理来件","兼理 05 席业务","接管全部退回件"}[i],371,392,302,40,c);
            for(int k=729;k<950;){
                int w=rand.Next(1,7);Fill(navy,k,301,w,106);k+=w+rand.Next(2,7);
            }
        }else{
            Ink("物 业  ·  拾 遗",261,31,524,54,cloud,true);
            Ink("第 08 席",231,160,562,126,navy,true);
            Ink("同一工号，留在一起",160,335,711,65,c);
        }
    }
    static void Tape(int i){
        g.ResetTransform();g.TranslateTransform(1024,1408+128*i);
        bool rev=i%2!=0;int c=rev?0xfaa851:0xffdc80;
        int edge=rev?0xa8312c:0x884527;
        Fill(c,0,0,1024,128);
        for(int j=0;j<970;j+=28){int x=j+27;Rule(edge,x,9,x+16,9,2);Rule(edge,x,118,x+16,118,2);}
        Fill(edge,rev?7:886,6,128,116);
        int n=rev?1:-1,o=rev?70:950;
        Shape(cloud,o+n*41,64,o-n*4,24,o-n*4,47,o-n*42,47,o-n*42,81,o-n*4,81,o-n*4,104);
        Ink(new string[]{"请   凭   工   号   认   领","仅 可 由 本 人 领 取","失物保管期限  ·  三个月","请勿自行销毁原件","第  08  席    /    又换了新牌"}[i],rev?266:119,36,635,57,edge,true);
        for(int j=0;j<86;j++){int x=rand.Next(2,1020),y=rand.Next(11,117);Rule(0xfce6a1,x,y,x+2,y,2);}
    }
    static void Fragments(bool back){
        g.ResetTransform();g.TranslateTransform(1024,back?704:0);
        int leaf=back?0xffefad:0xfff9e8;
        int c=back?jade:crimson;
        Fill(leaf,0,0,1024,704);
        Fill(c,0,0,1024,87);Fill(c,0,642,1024,62);
        for(int i=0;i<3;i++){
            int o=i*341;
            Ink((back?new string[]{"代办期满","归还原岗","签 收 栏"}:new string[]{"变更申请","第 08 席","继承范围"})[i],o+65,22,215,44,cloud,true);
            Ink((back?new string[]{"原应退回","原经办人","未签收"}:new string[]{"代为办理","林   遥","风险担保"})[i],o+48,132,240,61,navy,true);
            Ink((back?new string[]{"04 / 18","严主管","自 动 续 期"}:new string[]{"04 / 17","0417","整 组"})[i],o+65,244,209,60,c,true);
            for(int k=0;k<4;k++)Fill(0xc9bfb3,o+42,341+k*27,(k==3?168:257),3);
            Ink((back?new string[]{"到 期","拒 收","延 长"}:new string[]{"一 式 三 联","林 遥 经 办","代 签 有 效"})[i],o+71,654,194,33,cloud,true);
        }
        if(back){
            Ink("她 说 好 只 替 我 一 天 。",116,491,774,67,navy,true);
        }else{
            int[] Y={538,489,571,506};
            for(int n=0;n<3;n++){
                int o=n*341;
                using(Pen pen=new Pen(Tone(crimson),8)){
                    g.DrawBezier(pen,o,Y[n],o+114,Y[n],o+201,Y[n+1],o+341,Y[n+1]);
                }
                for(int m=0;m<2;m++){
                    int x=o+56+m*229,y=Y[n+m];
                    Disc(crimson,x,y,41);Ink((n+1+m).ToString(),x-13,y-24,26,48,cloud,true);
                }
            }
        }
        for(int i=0;i<28;i++)Rule(navy,22+35*i,622,22+35*i,615,2);
    }
    static void Main(string[] args){
        type.AddFontFile(Path.GetFullPath(args[0]));body=type.Families[0];
        using(Bitmap atlas=new Bitmap(2048,2048,PixelFormat.Format24bppRgb)){
            using(g=Graphics.FromImage(atlas)){
                g.Clear(Color.White);g.SmoothingMode=SmoothingMode.AntiAlias;
                for(int i=0;i<4;i++)Plastic(i);
                for(int i=0;i<5;i++)Tape(i);
                Fragments(false);Fragments(true);
            }
            atlas.Save(Path.Combine(args[1],"T_LostProperty.png"),ImageFormat.Png);
        }
    }
}

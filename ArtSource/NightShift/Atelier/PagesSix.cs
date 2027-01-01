// Original printed artwork used by the office scenery. No games, photos or videos
// are input to this build. Typeset on demand with the editor's bundled CJK font.
using System;
using System.IO;
using System.Drawing;
using System.Drawing.Text;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.Collections.Generic;
class PagesSix {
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

    const int pen=0x413f52,haze=0x93a1a0,brick=0xc55c43,cream=0xfff4d8,seal=0xab523b;
    static GraphicsState Place(float x,float y,float r=0,float size=1){
        var s=g.Save();g.TranslateTransform(x,y);g.RotateTransform(r);g.ScaleTransform(size,size);return s;}
    static void Paint(string txt,float x,float y,float sc,int tone=pen){
        using(Font fn=new Font("KaiTi",sc,FontStyle.Regular,GraphicsUnit.Pixel)){
            foreach(char c in txt){
                var s=Place(x,y+(float)rand.NextDouble()*2.1f,(float)rand.NextDouble()*2.8f-1.4f);
                g.DrawString(c.ToString(),fn,ColorOf(tone),-sc*.14f,0,StringFormat.GenericTypographic);
                g.Restore(s);x+=sc*1.021f;
            }
        }
    }
    static void Sketch(int tone,float w,params float[] coords){
        for(int j=0;j<3;j++)using(Pen p=new Pen(Color.FromArgb(j==0?180:76,Tone(tone)),w*(j>0?.47f:1))){
            float wave=j>0?6:1;
            PointF[] nodes=new PointF[coords.Length/2];
            for(int i=0;i<nodes.Length;i++){
                float x=coords[2*i]+wave*((float)rand.NextDouble()-.5f);
                float y=coords[2*i+1]+wave*((float)rand.NextDouble()-.5f);
                nodes[i]=new PointF(x,y);
            }
            g.DrawLines(p,nodes);
        }
    }
    static void Fly(float x,float y,float a,float z,int red,int shade){
        var s=Place(x,y,a,z);
        Path(shade,-94,8,84,-44,35,67,9,18);
        Path(red,-94,8,-23,-3,86,-46,7,28);
        Path(shade,-96,9,-20,-38,0,-1,51,-14,-22,12);
        Path(red,-23,-2,-48,-68,47,-13,11,3);
        Path(cream,-102,10,-31,1,13,-2,-22,8);
        Sketch(pen,2,-94,8,-20,14,18,42,86,-46,23,-10,-48,-68,-23,-2,-94,8);
        Sketch(pen,1.2f,-20,14,85,-46);g.Restore(s);
    }
    static void Illustration(int j){
        var s=Place(392,466,-5,.95f);
        for(int i=-230;i<=230;i+=46)for(int k=-210;k<=210;k+=42)Disc(0xd0bba0,i,k,1.2f);
        Round(0xf0d9a9,-197,-196,398,384,185);
        if(j==1){
            for(int n=0;n<3;n++){
                int x=-203+n*69,y=-134+n*48;
                Sketch(slate,6,x-9,y+294,x-56,y+268,x-104,y+288,x-33,y+304,x-10,y+283,x-13,y-49,x+147,y-64,x+165,y+133,x-13,y+149);
                Sketch(pen,3,x-18,y+160,x+165,y+146,x+135,y+175,x-60,y+192,x-26,y+164);
                Sketch(haze,5,x-14,y+177,x-9,y+267,x+64,y+267);
            }
            Fly(124,-121,-14,1.33f,brick,0x853851);
            Sketch(pen,3,-174,230,151,198,273,219);
        }else if(j==2){
            for(int n=0;n<6;n++){
                int y=179-n*47;
                Sketch(viridian,3,-184,y,189,y,243,y-26);
            }
            Sketch(slate,5,-221,50,-170,-80,0,-31,162,-79,211,50,51,121,-92,100,-221,50);
            Sketch(pen,3,-221,50,-42,7,0,-31,97,43,211,50,0,-31,-221,50);
            Ring(brick,1,-37,20,5);
            Fly(47,-167,-5,1.05f,brick,0xa2344b);
            for(int i=-2;i<=2;i++)Sketch(pen,2,201+i*22,-43,234+i*22,-177);
        }else if(j==3){
            for(int i=0;i<4;i++){
                var h=Place(-103+i*69,-87+i*34,14-i*14f);
                Sketch(pen,5,-111,-61,48,-107,124,42,65,142,-111,65,-111,-61);
                Sketch(viridian,3,-111,-61,26,-15,124,42,22,7,65,142);g.Restore(h);
            }
            Sketch(brick,5,-213,171,-88,-174,68,-60,204,-174,187,41,71,119,-28,13);
            Fly(122,184,12,.68f,viridian,slate);
        }else if(j==4){
            for(int k=0;k<3;k++){
                int w=185-46*k,yy=157-79*k;
                Round(k==0?brick:k==1?0xe88b69:0xffeed4,-w,yy-89,w*2,83,15);
                Sketch(pen,3,-w,yy-14,-w+1,yy-89,w,yy-89,w,yy-14);
                for(int z=27-w;z<w;z+=41)Disc(cream,z,yy-74,11);
            }
            for(int k=-1;k<2;k++){
                int x=k*47;Fill(viridian,x-8,-160,16,73);
                for(int m=0;m<3;m++)Rule(cream,x-8,-99-21*m,x+8,-107-21*m,5);
                Path(brick,x,-166,x+10,-187,x,-212,x-10,-187);
            }
            Sketch(pen,4,-217,152,219,152,204,169,-201,169,-219,152);
            Fly(145,-65,33,.7f,brick,seal);
            Fly(-147,-62,-32,.77f,azure,slate);
        }else if(j==5){
            Path(slate,-170,184,-169,-184,22,-216,83,-137,83,130);
            Path(0xfff8e5,-155,183,-152,-168,9,-199,69,-131,69,117,198,215);
            Sketch(pen,5,-174,211,-171,-193,27,-218,90,-142,91,125,218,211);
            Sketch(pen,3,-151,161,-145,-158,4,-187,58,-128);
            Fly(38,-34,-23,1.2f,brick,plum);
        }else{
            for(int j0=0;j0<=13;j0++)
                Sketch(haze,2,-183+j0*22,120-j0*16,-93+j0*22,116-j0*16);
            Fly(-102,61,28,1.25f,0x527085,0x293455);
            for(int k=0;k<31;k++) {
                float t=k*.21f;
                if(k%2==0)Sketch(0xc68f6c,2,94+85*(float)Math.Cos(t),-71+61*(float)Math.Sin(t),94+85*(float)Math.Cos(t+.16f),-71+61*(float)Math.Sin(t+.16f));
            }
        }
        g.Restore(s);
    }
    static readonly string[] days={"","四月十三日","四月十四日","四月十五日","四月十六日","四月十六日","四月十七日"};
    static readonly string[] entries={
        "",
        "我把日记藏在了桌脚下。|小车还记得回来找我。||今天纸堆得好高。|要是妹妹还像小时候那样，|踩着椅子就能爬上来……",
        "他又退回了我的设计稿。|五点之前，要它能飞。||小时候我在纸上画，|妹妹总会钻到桌子底下，|从另一头把翅膀撑开。",
        "今天被领导骂了。||他说，这里再方一点。|又说，不要有棱角。||我站在门边想了好久。|是不是我站错了地方？",
        "今天是妹妹的生日。||我说，这份画完就回去。|她把厨房的灯打开了，|说这样我在楼下就能看见。||就差最后一点了。",
        "门开了。||我跑过好长好长的走廊，|手里还攥着给她的纸鸟。",
        "可是，|我还是没能赶上妹妹的生日。||她替我留的灯，|天亮了才熄。"
    };
    static void Spread(int index){
        g.Clear(Tone(0xf3dfb8));
        for(int i=0;i<1536;i++){
            int v=(int)(18*Math.Abs(i-768)/768-39*Math.Exp(-Math.Abs(i-768)/21.0));
            int rgb=(Math.Min(255,241+v)<<16)+(Math.Min(255,230+v)<<8)+201+v;
            Fill(rgb,i,0,1,960);
        }
        for(int k=0;k<23000;k++){
            int x=rand.Next(1536),y=rand.Next(960);
            Fill((k%4==0?0xeddaaf:0xf6e8ca),x,y,rand.Next(1,4),1);
        }
        Rule(0xba9376,769,0,769,960,1.6f);
        for(int x=0;x<=1;x++){
            int off=x*768;
            for(int i=0;i<12;i++)Rule(0xd6cebb,off+82,218+i*56,off+688,218+i*56,1.1f);
            Rule(0xdabca3,off+70,54,off+70,895,1.4f);
        }
        Illustration(index);
        Paint("林 遥",532,800,28,seal);
        Paint(days[index],872,104,32,seal);
        var t=entries[index].Split('|');
        for(int i=0;i<t.Length;i++)
            Paint(t[i],876,235+i*56,index==6?39:37,index==6&&i==1?seal:pen);
        Paint((2*index+17).ToString(),1397,866,23,0x7b6755);
        Sketch(0xc2a580,2,1473,955,1484,898,1535,876);
        Path(0xc6a570,1460,960,1536,879,1536,960);
        Path(0xf7e7c6,1460,960,1467,892,1536,879);
        Sketch(0xc79362,2,1460,960,1467,892,1536,879);
    }
    public static void Main(string[] args){
        type.AddFontFile(args[0]);body=type.Families[0];string root=args[1];
        for(int k=1;k<=6;k++){int j=k;Png(root,"Leaf"+k,1536,960,()=>Spread(j));}
    }
}
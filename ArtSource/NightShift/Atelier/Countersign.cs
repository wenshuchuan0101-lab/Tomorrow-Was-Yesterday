// Original printed artwork used by the office scenery. No games, photos or videos
// are input to this build. Typeset on demand with the editor's bundled CJK font.
using System;
using System.IO;
using System.Drawing;
using System.Drawing.Text;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.Collections.Generic;
class Countersign {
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
    static void Crest(int x,int y,int u,int v,bool reverse){
        Path(u,x-83,y-7,x-26,y-31,x+71,y+25,x+11,y+39,x-12,y+59);
        Path(v,x-20,y-22,x-47,y-92,x+58,y+8,x+15,y+22);
        Path(v,x+71,y+25,x+100,y+9,x+42,y+3);
    }
    static void Mark(int id){
        Fill(paper,0,0,512,512);
        int[] p={scarlet,juniper,azure,plum,yolk,sky};
        int c=p[id%6];
        if(id<3||id==13){
            c=id==13?juniper:scarlet;
            string[] msg={"退回原件","0417","当面核对","受 理"};
            if(id==13)Fill(0xe2f3d0,0,0,512,512);
            Ring(c,256,256,230,12);Ring(c,256,256,210,4);
            for(int k=0;k<20;k++){
                double a=k*2*Math.PI/20;
                Disc(c,256f+(float)Math.Cos(a)*190,256f+(float)Math.Sin(a)*190,4.7f);
            }
            Fill(paper,30,168,451,166);
            Round(c,23,179,466,142,14);
            Ink(msg[id==13?3:id],68,202,376,98,paper,true);
            if(id==0){Path(c,192,112,248,70,248,96,305,96,305,139,248,139,248,156);}
            if(id==1){Disc(c,257,93,33);Round(c,198,126,118,31,12);}
            if(id==2){Disc(c,202,106,34);Disc(c,304,106,34);Rule(c,213,109,290,109,15);}
            if(id==13){Rule(c,185,99,236,132,21);Rule(c,236,132,319,64,21);}
            Ink(id==13?"本人签收":"复写专用",163,351,186,48,c,true);
        } else if(id<6){
            Fill(id==3?0xffe8c0:id==4?0xfce9c9:0xffefd4,0,0,512,512);
            string[] top={"退件处理单","代签人档案","签字人专用"};
            string[] row={"退回原件","代签人","当面核对"};
            Ink(top[id-3],37,32,224,42,night,true);Fill(juniper,32,98,448,6);
            for(int j=0;j<6;j++)Rule(slate,33,111+j*48,479,111+j*48,3);
            Rule(slate,33,112,33,351,3);Rule(slate,479,112,479,351,3);Rule(slate,192,112,192,351,3);
            Ink("时   间",57,121,112,28,slate);Ink("04   /   17",223,121,178,28,night);
            Ink("姓   名",57,169,112,28,slate);Ink("编   号",57,218,112,28,slate);
            Ink("0417",225,216,121,33,scarlet,true);
            Ink(row[id-3],52,379,216,70,juniper,true);
            for(int j=0;j<31;j++){int w=rand.Next(1,5);Fill(night,320+j*5,385,w,62);}
        } else if(id==6||id==7){
            c=id==6?0x205281:0x8b3551;Fill(c,0,0,512,512);
            for(int i=0;i<12;i++)Fill(paper,41,20+i*42,8,8);
            Rule(yolk,73,12,73,499,3);Rule(yolk,434,12,434,499,3);
            Ink(id==6?"原":"复",134,67,244,156,biscuit,true);Ink(id==6?"件":"写",134,276,244,156,biscuit,true);
        } else if(id>=8&&id<=12){
            string[] x={"被退回","经办人","需本人","签字室","已结清"};
            string[] y={"送回原件", "0417", "当面核对","原件亲启","请通行"};
            c=id==11?plum:id==12?juniper:night;
            Fill(c,0,0,512,512);
            Round(id==11?peach:yolk,14,18,484,137,16);
            Ink("明日事务所",52,58,270,56,c,true);
            Ink("0"+(id-7),373,48,90,77,c,true);
            Ink(x[id-8],52,188,403,130,paper,true);Rule(biscuit,31,351,481,351,5);
            Ink(y[id-8],80,391,352,76,id==11?peach:yolk,true);
        } else if(id==14){
            Fill(0xffbf49,0,0,512,512);
            for(int k=0;k<3;k++)
                Path(night,60,176+k*132,256,55+k*132,452,176+k*132,452,241+k*132,256,131+k*132,60,241+k*132);
        } else if(id==15){
            Fill(night,0,0,512,512);Ring(yolk,256,256,210,11);
            Crest(252,250,biscuit,sky,false);Tooth(yolk,342,133,35);
            Ink("亲 启",177,341,158,52,biscuit,true);
        }
    }
    static void Main(string[] argv){
        type.AddFontFile(argv[0]);body=type.Families[0];
        using(Bitmap atlas=new Bitmap(System.IO.Path.Combine(argv[1],"T_OfficeInk.png")))
        using(Graphics stage=Graphics.FromImage(atlas)){
            g=stage;g.SmoothingMode=SmoothingMode.AntiAlias;
            for(int k=0;k<16;k++){
                var old=g.Save();g.TranslateTransform((k%8)*512,(6+k/8)*512);
                g.SetClip(new Rectangle(0,0,512,512));Mark(k);g.Restore(old);
            }
            atlas.Save(System.IO.Path.Combine(argv[1],"T_Countersign.png"),ImageFormat.Png);
        }
    }
}

// Original printed artwork used by the office scenery. No games, photos or videos
// are input to this build. Typeset on demand with the editor's bundled CJK font.
using System;
using System.IO;
using System.Drawing;
using System.Drawing.Text;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.Collections.Generic;
class Workstation {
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
    // The same stepped horizon is printed on the canteen poster, letterhead and the waiting desktop.
    static void Bay(int c,bool leader){
        bool dusk=c==1, late=c>=2;
        int[] t=dusk?new int[]{0x703d6a,0xe17461,0xffad70,0xfbb46f,0xa7526a,0x573a67,0x303455}:
            late?new int[]{0x24315c,0x3d68aa,0x69becd,0xb0eee2,0x286399,0x363c7a,0x202748}:
            new int[]{0xff8f62,0xfeb268,0xffdf9b,0xfff6cb,0x59b6b5,0x237d96,0x224565};
        Fill(t[0],0,0,1024,512);
        Fill(t[1],0,95,1024,417);
        Fill(t[2],0,172,1024,340);
        Disc(t[3],750,188,135);
        for(int i=0;i<6;i++){
            int x=(i*491)%1000,y=70+(i*13)%65;Round(i%2==0?t[1]:t[2],x,y,138,7,3);
        }
        if(late)for(int i=0;i<31;i++)Tooth(t[3],(421*i+150)%1004,(i*67+5)%97,i%6+2);
        for(int i=0;i<3;i++){
            int y=228+i*64,r=i*213;
            Path(t[i+4],-50,y,220-r/2,y-46,395-r/2,y+5,550,y-25+r/22,690,y+8,835,y-r/4,1080,y-5,1080,560,-50,560);
            for(int k=0;k<21;k++){
                int x=-52+k*(52+i*3)+i*17,h=24+((i+7)*(k+1)*67)%102;
                if(x>496&&x<826)continue;
                Fill(t[i+4],x,y+14-h,43+9*i,h+12);Fill(t[i+4],x+4,y-h,24+9*i,21);
                for(int n=0;n<4;n++)if((k+i+n)%3==1)Fill(t[i+3],x+9,y-h+19+n*14,15,6);
            }
        }
        if(!leader){
            Fill(t[4],0,352,1024,160);
            for(int i=0;i<8;i++){
                int x=676+(i*379)%125,y=358+i*16;
                Fill(i%2==0?t[2]:t[3],x,y,61+8*i,6);Fill(t[5],i*435%925,y+7,71+i*4,4);
            }
            Path(t[6],-10,276,206,319,318,380,480,403,534,461,875,500,1024,493,1024,516,-10,516);
            Fill(paper,332,326,19,60);Fill(t[6],325,312,32,22);Disc(yolk,341,323,7);
            Path(t[6],320,312,341,292,363,312);
        }
        Gls(552,212,22,night);Gls(597,194,14,night);
        if(!leader)return;
        // The new-hire presentation already contains the impossible climb.
        Path(night,434,522,443,470,1090,133,1090,522);
        for(int i=0;i<8;i++) {
            int x=385+i*92,y=462-i*49;
            int tone=i%3==0?sky:i%3==1?yolk:scarlet;
            Path(t[6],x,y,x+114,y,x+205,y-16,x+205,y+223,x,y+216);
            Path(tone,x,y,x+114,y,x+205,y-16,x+85,y-16);
            Fill(tone,x,y,114,7);
        }
        Tooth(t[3],966,65,17);Tooth(t[3],912,74,6);
    }
    static readonly int[] roles={sea,peach,yolk,sky,0xbaa8f2,0xfb7c87,0x79ddbc,biscuit};
    static readonly string[] heads={"传达室","人事处","账务组","转接席","退件室","印务科","带教组","实习席"};
    static readonly string[] main={"内部信箱","到岗登记","出勤汇总","呼叫记录","收发清单","打样预览","今日排班","第一天"};
    static readonly string[] heads2={"确认收到","仅展示在岗","本月核算","通话中","退回寄件人","副本 17","已更新","从这里开始"};
    static void Shell(int k){
        int ink=roles[k];
        Fill(0x192944,0,0,1024,512);Fill(0x24385a,0,0,222,512); 
        Reach(60,56,.6f,ink);Ink("明日事务",104,40,94,24,paper,true);
        Rule(0x51678a,22,111,203,111,2);
        Ink("0"+(k+1),33,157,126,86,ink,true);
        Ink(heads[k],35,281,130,37,paper,true);
        for(int j=0;j<3;j++)Round(j==0?ink:0x4b6383,38,380+j*26,89-j*13,8,3);
        Disc(ink,197,468,5);
        Ink(main[k],271,44,176,41,paper,true);Rule(0x51678a,273,112,975,112,2);
        Round(ink,759,38,213,52,16);string hint=heads2[k];Ink(hint,786,52,156,23,night,true);
    }
    static void Work(int k){
        int tint=roles[k];Shell(k);
        if(k==5){
            for(int j=0;j<3;j++){
                int x=278+233*j;
                Round(paper,x,159,206,268,12);
                Fill(scarlet,x+23,186,29,28);Fill(azure,x+67,192,98,14);
                for(int i=0;i<5;i++)Fill(0x8e8c91,x+23,252+21*i,144-i*5,6);
                Ring(j==2?scarlet:azure,x+136,367,40,7);Ink((15+j).ToString(),x+111,350,46,31,j==2?scarlet:azure,true);
            }
        }else if(k==3){
            for(int i=0;i<70;i++){
                double h=.25+Math.Abs(Math.Sin(i*.9)+Math.Sin(i*2.3))*.4;
                float r=(float)(100*h*(1.65-Math.Abs(39-i)/32.0));
                Fill(i<41?tint:viridian,275+10*i,254-r,6,2*r);
            }
            Ink("分机    08",274,397,161,31,0xa1dbe1,true);
            Ink("转  接",564,403,70,19,paper);
            for(int i=0;i<4;i++)Rule(sea,664+i*21,414,677+i*21,414,5);
            Ink("未接    17",796,394,162,33,yolk,true);
        }else if(k==2||k==6){
            for(int i=0;i<7;i++){
                int x=275+i*101,j=(i*17+13)%5;
                Round(0x233958,x,152,84,237,19);
                int h=(k==2?45+j*26+i*5:181);
                Round(i==5?scarlet:tint,x,389-h,84,h,20);
                if(k==6)for(int p=0;p<2;p++)Rule(night,x,271+p*59,x+84,271+p*59,8);
                Ink((k==2?(9+i).ToString():"一二三四五六日"[i].ToString()),x+22,414,39,22,paper,true);
            }
        }else {
            string[][] rows={
                new string[]{"东堤邮局","上周退信","寄往明天","未送达"},
                new string[]{"实习登记","请假申请","代班申请","长期代办"},
                new string[4],new string[4],
                new string[]{"原  件","复  写","副  本","补  打"}};
            for(int j=0;j<4;j++){
                int y=145+j*84;Round(j==1?0x354c6b:0x253858,270,y,704,71,14);
                if(k==1){Disc(tint,318,y+26,14);Round(tint,295,y+43,46,13,6);}
                else {Round(tint,296,y+18,54,37,5);Rule(night,294,y+17,322,y+39,4);Rule(night,322,y+39,350,y+17,4);}
                Ink(rows[k][j],390,y+20,134,30,paper,true);
                Fill(0x8298ac,566,y+29,190-j*18,10);
                Ink(k==4?"04 17":(j==1?"···":"0"+(j+1)),854,y+20,81,27,j==1?peach:tint,true);
            }
        }
    }
    static readonly string[] queue={"新同事，欢迎","签收队列","同一份退件","转接中","未发出的信","本月全勤","确认归还"};
    static readonly string[] clue={"今天从这里开始","待签收     01","请本人复核本人","来自分机    04","收件人    小满","一份工作，三次在岗","工作交还本人"};
    static void Queue(int n){
        if(n==0||n==3||n==4){
            Bay(n==0?0:n==3?1:2,false);
            Round(night,38,38,442,246,26);Reach(95,94,.52f,peach);Ink("明日事务",142,78,152,30,paper,true);
            Ink(queue[n],75,146,328,54,paper,true);
            Ink(clue[n],75,230,210,26,sky);
            if(n==4){Round(plum,32,389,508,89,12);Ink("今天的也替你留着。",65,417,373,34,0xffd3ae,true);}
            else {Round(night,31,389,177,89,12);Ink("08",60,412,73,45,sky,true);Disc(yolk,172,436,8);}
        }else{
            Fill(n==2?0x3b223b:0x193553,0,0,1024,512);
            Reach(72,73,.72f,n==2?peach:sky);Ink("事务  /  08",128,56,186,32,paper,true); 
            Ink(queue[n],62,191,n==2?453:351,74,paper,true);Ink(clue[n],66,329,n==2?256:278,36,n==2?0xffaaa7:sky,true);
            for(int i=0;i<7;i++){
                int tone=(n==1&&i==0)||n==6?sea:n==2?scarlet:0x527397;Round(tone,65+50*i,414,40,10,5);
            }
            for(int p=2;p>=0;p--){
                int x=611+p*39,y=51+p*23;Round(p==0?paper:p==1?biscuit:peach,x,y,278,366,22);
                Ink("04 17",x+34,y+46,137,43,slate,true);for(int i=0;i<4;i++)Fill(0x998681,x+32,y+122+i*25,186-17*i,8);
                int stamp=n==2?scarlet:juniper;
                Ring(stamp,x+181,y+276,58,8);
                if(n==2||n==6)Ink(n==6?"还":"退",x+150,y+243,60,64,stamp,true);
                else{Rule(stamp,x+147,y+272,x+172,y+298,13);Rule(stamp,x+172,y+298,x+210,y+254,13);}
            }
        }
    }
    static void Meeting(bool promotion){
        Bay(promotion?1:0,true);
        Round(night,39,40,621,265,8);Reach(102,98,.64f,promotion?yolk:peach);Ink("明日事务",166,81,136,32,paper,true);
        Ink(promotion?"晋升公示":"新同事，欢迎",83,153,422,72,paper,true);
        Ink(promotion?"04 17  /  责任席位":"让今天，比昨天再多一步",86,246,351,27,sky,true);
    }
    static void Main(string[] a){
        type.AddFontFile(System.IO.Path.GetFullPath(a[0]));body=type.Families[0];
        for(int i=0;i<7;i++){
            Png(a[1],"Station0"+(i+1),1024,512,delegate{Work(i);});
            Png(a[1],"Inbox0"+i,1024,512,delegate{Queue(i);});
        }
        Png(a[1],"NewStaff",1024,512,delegate{Meeting(false);});
        Png(a[1],"Prize",1024,512,delegate{Meeting(true);});
    }
}

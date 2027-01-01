// Original printed artwork used by the office scenery. No games, photos or videos
// are input to this build. Typeset on demand with the editor's bundled CJK font.
using System;
using System.IO;
using System.Drawing;
using System.Drawing.Text;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.Collections.Generic;
class DeparturePress {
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
    const int dark=0x1b3752, red=0xe14346, blue=0x2259ad, yellow=0xffc52d, W=0xffffff,cream=0xfff9da, cyan=0x009994,lav=0xe3ebff;
    static string[] names={"考勤管理","绩效考核","临时代办","实习手册","人事异动","工作交接","晋升评定","审批细则","每日报表","自愿加班","责任认定","薪资明细"};
    static string[] note={"早退核验","超额指标","请勿退回","常用表单","内部调阅","永久保管","建议提拔","退件归档","每日更新","自愿申请","终身有效","按月核算"};
    static string[] en={"ATTENDANCE","PERFORMANCE","DELEGATION","HANDBOOK","PERSONNEL","HANDOVER","PROMOTION","APPROVAL","DAILY REPORT","OVERTIME","LIABILITY","PAYROLL"};
    static void Mark(float x,float y,int size,int color,string title){
        var s=g.Save();g.TranslateTransform(x,y);g.RotateTransform(-14);
        Ring(color,0,0,size,6);Ring(color,0,0,size-10,1);
        Ink(title,-size*.78f,-size*.22f,size*1.56f,size*.49f,color,true);
        Ink("04 . 17",-size*.44f,size*.37f,size*.88f,size*.21f,color);
        Disc(color,0,-size*.52f,size*.10f);
        g.Restore(s);
    }
    static void Bars(float x,float y,int w,int h,int col=dark){
        for(int i=0;i<w;i+=rand.Next(4,8))Fill(col,x+i,y,rand.Next(1,4),h);
    }
    const int plum=0x382d49, tin=0x255265, sand=0xffedc4, tangerine=0xea6448, lake=0x277f8b;
    static void Pin(float x,float y,int col){
        PointF[] wing={new PointF(x-94,y-25),new PointF(x-11,y+13),new PointF(x+32,y-66),new PointF(x+21,y+31),new PointF(x+72,y+22),new PointF(x+31,y+52),new PointF(x-17,y+50)};
        g.FillPolygon(ColorOf(col),wing);
    }
    static void Ticket(){
        Fill(0xffefd4,0,0,1024,512);
        Fill(0x9ad7d9,0,0,1024,116);
        for(int j=0;j<3;j++)Fill(lake,0,104+j*6,1024,3);
        Ink("东  堤  线",46,33,187,53,tin,true);
        Ink("COAST  /  LOCAL    SERVICE",262,54,301,21,tin);
        Ink("单  程",651,44,90,33,tin,true);
        Disc(0xf2a354,636,291,111);
        for(int i=0;i<11;i++)Fill(i<4?0xf0e1cb:0xffefd4,456,266+14*i,324,5+i*.53f);
        Ink("东堤站",46,171,293,80,tin,true);
        Rule(tin,368,210,495,210,6);Rule(tin,472,188,495,210,6);
        Ink("海湾",558,173,154,82,tin,true);
        Ink("06:17",44,310,234,91,plum,true);
        Ink("04  / 17",351,349,127,34,tin,true);
        Ink("两 人 同 行",533,342,198,39,tin,true);
        Rule(tangerine,36,448,770,448,4);
        Ink("A 0 0 0 4 1 7",43,466,165,17,tin,true);
        Ink("站 台  0 2        /         开 车 后  不  退  票",355,464,375,18,tin);
        Fill(tangerine,794,0,230,512);
        for(int i=0;i<32;i++)Fill(sand,791,3+i*16,6,10);
        Pin(908,114,sand);
        Ink("02",832,233,146,121,sand,true);
        Bars(833,389,140,66,sand);
    }
    static void Letter(){
        Fill(0xfff5da,0,0,768,1024);
        Fill(0xe35843,0,0,25,1024);
        Ink("人 事 处",78,66,132,34,tangerine,true);
        Ink("04  /  17     .     TEMPORARY  PASS",395,73,294,23,tin);
        Fill(tangerine,76,137,619,5);
        Ink("实习录用通知",73,192,496,87,tin,true);
        Ink("欢迎加入。",81,339,203,41,tin,true);
        Ink("报到地点",79,478,157,36,lake);
        Ink("05 号会议室",342,472,248,48,tin,true);
        Fill(0xc1c3b7,77,549,616,2);
        Ink("紧急联系人",76,597,195,35,lake);
        Ink("林 遥",345,587,138,50,tin,true);
        Fill(0xc1c3b7,77,673,616,2);
        Ink("请于五个工作日内完成报到。",78,735,359,28,plum);
        Ink("实习期间请佩戴工牌。",78,808,309,28,plum);
        Mark(592,832,95,red,"人事部");
        Bars(81,928,307,44,tin);
    }
    static void Sign(int i){
        string[] head={"东 堤 站","人 事 处","实 习 专 列","进  站","待  录  取","请 勿 迟 到","公 务 通 道","海 岸 方 向","迟 到 扣 款","待 审 批","转 正 申 请","员 工 入 口"};
        string[] body2={"EAST  PIER","PERSONNEL","INTERNS ONLY","ENTRANCE","PENDING","ON  TIME","STAFF  ONLY","TO  THE  SEA","LATE  FEE","REVIEW","PROMOTION","EMPLOYEES"};
        int[] swatch={lake,red,blue,tin,tangerine,plum};
        int tone=swatch[i%6];
        Fill(tone,0,0,512,256);
        Fill(cream,16,16,480,224);Fill(tone,20,20,472,216);
        Ink(head[i],56,53,398,90,cream,true);
        Ink(body2[i],89,178,331,27,cream);
    }
    static void Clock(){
        Fill(tin,0,0,512,512);
        Disc(sand,256,256,248);Ring(tin,256,256,232,3);Ring(tangerine,256,256,225,2);
        for(int i=0;i<60;i++){
            var s=g.Save();
            g.TranslateTransform(256,256);g.RotateTransform(i*6);
            Fill(tin,-(i%5==0?6:2),-216,i%5==0?12:4,i%5==0?29:14);
            g.Restore(s);
        }
        for(int i=1;i<=12;i++){
            float a=(float)(i*Math.PI/6),w=i>=10?58:31;
            Ink(i+"",256-w/2+(float)Math.Sin(a)*157,235-(float)Math.Cos(a)*157,w,46,tin,true);
        }
        Ink("东堤",217,161,78,30,tangerine,true);
        Ink("PIER",211,318,90,23,tin);
        Disc(tangerine,256,256,17);Disc(tin,256,256,8);
    }
    static void Main(string[] a){
        type.AddFontFile(Path.GetFullPath(a[0]));body=type.Families[0];
        using(Bitmap atlas=new Bitmap(2048,2048,PixelFormat.Format24bppRgb)){
            using(g=Graphics.FromImage(atlas)){
                g.Clear(Color.White);g.SmoothingMode=SmoothingMode.AntiAlias;
                Ticket();
                g.TranslateTransform(1024,0);Letter();g.ResetTransform();
                g.TranslateTransform(0,512);Clock();g.ResetTransform();
                g.TranslateTransform(512,512);
                Fill(sand,0,0,512,512);
                for(int i=0;i<10;i++){
                    Fill(i%2==1?0xffe1b7:cream,0,52*i,512,52);
                    Bars(36,51*i+4,275,21);Ink("04    /   17",360,51*i+4,107,22,plum);
                }
                g.ResetTransform();
                for(int i=0;i<12;i++){
                    g.TranslateTransform(512*(i%4),1024+256*(i/4));
                    Sign(i);g.ResetTransform();
                }
            }
            atlas.Save(Path.Combine(a[1],"T_Departures.png"),ImageFormat.Png);
        }
    }
}

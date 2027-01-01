// Original printed artwork used by the office scenery. No games, photos or videos
// are input to this build. Typeset on demand with the editor's bundled CJK font.
using System;
using System.IO;
using System.Drawing;
using System.Drawing.Text;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.Collections.Generic;
class Counterfoil {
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

    const int deep=0x1c354b, red0=0xc23836, tape=0xeec76c, paper=0xfff6df, gray=0x9c9e97;
    static string[] names2={"练习单","加班申请","调班申请","代班回执","换班申请","复核申请","复核申请"};
    static string[] messages={"样本有效。请在右下角签收。","留守名单外，另需一人接线。","小满今晚需要留在医院。","替小满接线，项目照常交付。","代班转为日常，请长期排班。","记录无误。请将原件重新签收。","复核额度已满，改由本人批准。"};
    static void Draw(int i){
        Fill(paper,0,0,1024,1440);
        int color=i==0?cyan:i>=5?blue:red0;
        Fill(color,0,0,1024,31);
        Fill(color,52,87,39,42);
        Ink("收 件 处",113,86,153,40,color,true);
        Ink("原件",828,89,122,43,color,true);
        Fill(deep,55,171,900,5);
        Ink(names2[i],56,219,406,94,deep,true);
        Ink("0"+i,854,230,92,76,color,true);
        Ink(messages[i],60,365,844,47,deep);
        Fill(color,51,468,47,147);
        Fill(0xf2e1bd,98,468,858,147);
        Ink("单号",130,513,143,60,deep,true);
        Ink(i==2?"0471":"0417",457,487,351,112,deep,true);
        Ink("经办",68,683,161,76,deep,true);
        Ink("复核",68,848,161,76,deep,true);
        for(int j=0;j<2;j++){
            int y=654+166*j;
            Fill(gray,59,y+137,880,3);
            if(i==4&&j==0)continue;
            var saved=g.Save();
            g.TranslateTransform(496,y+22+j*8);
            g.RotateTransform(-3-i%3);
            Ink(j==0||i==6?"林 遥":"周 芮",0,0,250,100,j==0||i==6?0x15446e:0x422e52,true);
            Rule(blue,-11,111,274,105,3);
            g.Restore(saved);
        }
        Ring(0xeab596,686,1151,149,3);
        Ink("签 收",624,1128,134,48,0xd19284);
        Bars(59,1073,251,59,deep);
        Ink("04   /   17",62,1162,210,43,deep,true);
        Ink("08  -  双人复核",61,1231,275,36,deep);
        Fill(deep,59,1329,898,3);
        Ink("一 式 两 份     /     蓝 联 留 底",69,1350,396,36,deep,true);
        Ink("OFFICE     04",681,1351,269,34,color,true);
    }
    static void Main(string[] args){
        type.AddFontFile(Path.GetFullPath(args[0]));body=type.Families[0];
        for(int i=0;i<7;i++)
        using(Bitmap atlas=new Bitmap(1024,1440,PixelFormat.Format24bppRgb)){
            using(g=Graphics.FromImage(atlas)){
                g.Clear(Color.White);g.SmoothingMode=SmoothingMode.AntiAlias;
                Draw(i);
            }
            // Match the existing 18.3 x 25.8 cm page with a power-of-two UV texture.
            using(Bitmap size=new Bitmap(1024,1024,PixelFormat.Format24bppRgb)){
                using(var surface=Graphics.FromImage(size)){
                    surface.InterpolationMode=InterpolationMode.HighQualityBicubic;
                    surface.DrawImage(atlas,new Rectangle(0,0,1024,1024));
                }
                size.Save(Path.Combine(args[1],"T_DeskForm0"+i+".png"),ImageFormat.Png);
            }
        }
    }
}

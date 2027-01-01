// Original printed artwork used by the office scenery. No games, photos or videos
// are input to this build. Typeset on demand with the editor's bundled CJK font.
using System;
using System.IO;
using System.Drawing;
using System.Drawing.Text;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.Collections.Generic;
class OfficePress {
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
    static void Cover(int i){
        int c=0xFFFFFF,d=(i%2==0)?0xa9a9a9:0xadadad;
        Fill(0x030303,0,0,512,512);
        for(int k=0;k<38;k++)Fill(0x272727,0,27*k,512,1);
        Fill(0x585858,2,0,24,512);Fill(0x353535,44,0,4,512);
        Fill(c,63,54,385,4);
        Ink("04 / 17   .   OFFICE  OF   RECORDS",64,27,280,13,cream);
        Ink((i+1).ToString("00"),383,74,66,44,0xe0dee4,true);
        if(i%3==0||i%3==2) {
            Ink(names[i],63,134,387,68,c,true);
            Ink(en[i],67,218,246,15,cream,true);
            Fill(d,63,270,385,3);
            for(int j=0;j<9;j++) Rule(0x6a6a6a,67+j*19,314,281+j*19,435,6);
            for(int j=0;j<3;j++) Disc(0xd6ddd9,76+j*22,456,7);
        }else{
            Fill(0xd6dbe0,66,96,92,273);
            Ink(names[i].Substring(0,2),187,99,206,82,c,true);
            Ink(names[i].Substring(2,2),187,196,206,82,c,true);
            Ink(en[i],191,308,219,16,cream);
            for(int j=0;j<9;j++)Fill(0xf9f9f9,80,114+j*28,60,3);
        }
        Ink("第 "+(i+1).ToString("00")+" 卷",67,466,89,17,c);
        Bars(359,449,79,29);
    }
    static void Spine(int i){
        Fill(0x080808,0,0,512,512);Fill(0x505050,0,0,512,20);
        Fill(0x393939,0,440,512,60);
        for(int j=0;j<4;j++) Ink(names[i][j].ToString(),84+53*j,90,47,287,W);
        for(int j=0;j<4;j++) Ink(note[i][j].ToString(),324+j*31,156,27,181,W);
        Fill(W,50,52,3,387);Fill(W,69,52,2,387);
        Ink((i+1).ToString("00"),13,130,32,231,W);
        for(int j=0;j<4;j++) Fill(W,458+j*9,48,3,346);
    }
    static void Page(int i){
        Fill((i==2)?0xe5effa:0xfffbef,0,0,512,512);
        int steel=0x808997;
        Ink(names[i]+"登记表",59,43,281,29,dark,true);
        Ink("档案处 /  0417",365,53,96,13,red);
        Fill(blue,48,90,420,3);Ink("签发部门      日期      编号          承办人       备注",54,108,372,12,dark);
        for(int k=0;k<14;k++){
            int y=133+k*20;
            Fill(steel,51,y,414,1);
            for(int j=0;j<5;j++)Fill(steel,55+80*j,y+8,rand.Next(12,71),4);
            if((k+i)%4==1)Fill(0xe54e3e,129,y+12,144,2);
        }
        for(int k=0;k<6;k++)Fill(steel,49+k*83,132,1,262);
        Ink("经办人签字",300,419,84,13,dark);
        Ink("林遥",392,413,49,26,blue);
        if(i>0)Mark(354,334,75,red,(i==1?"退回":i==2?"审核":i==3?"作废":"代签"));
        Bars(56,438,101,29);Ink("TWY   0417   -   08",233,466,132,9,steel);
    }
    static void Edge(){
        Fill(0xf4f4ef,0,0,512,512);
        for(int y=0;y<512;y+=rand.Next(2,5)){
            int c=rand.Next(168,241);
            int col=(c<<16)+(c<<8)+c-3;
            Fill(col,0,y,512,rand.Next(1,4));
            Fill(0xc8c3bf,rand.Next(30,460),y,rand.Next(20,120),1);
        }
        Fill(0x968f93,0,0,512,16);Fill(0xc3bdaf,0,16,512,19);
        Fill(0xb9afb1,0,491,512,21);
    }
    static void Ruler(){
        Fill(0xffdc53,0,0,512,512);Fill(0xf3a21e,0,414,512,97);
        for(int i=0;i<60;i++){
            float X=17+i*8;
            Fill(dark,X,0,i%5==0?3:1,i%10==0?176:i%5==0?128:76);
            if(i%10==0)Ink((5+i/10).ToString(),X-5,185,15,74,dark,true);
        }
        Ink("绩 效 刻 度   /   KPI",322,348,124,41,dark,true);
    }
    static void Seal(int i){
        string[] title={"代班","退回","批准","超时","自愿","收件","作废","已阅"};
        Fill(0xfff7e3,0,0,512,512);
        Mark(256,256,209,(i%3==0)?blue:red,title[i]);
    }
    static void Odds(int i){
        if(i==40) {
            Fill(cream,0,0,512,512);
            Ring(dark,256,256,233,9);
            for(int j=0;j<60;j++){
                var s=g.Save();g.TranslateTransform(256,256);g.RotateTransform(j*6);
                Fill(j%5==0?red:dark,-3,202,j%5==0?9:4,j%5==0?25:16);
                g.Restore(s);
                if(j%5==0){float A=(float)(j*Math.PI/30.0);Ink(((j==0)?12:j/5).ToString(),241+169*(float)Math.Sin(A),237-169*(float)Math.Cos(A),28,34,dark,true);}
            }
        }else if(i==41){
            Fill(0x8bdfcc,0,0,512,512);Ring(0x208465,256,256,151,8);
            Ink("工资",165,199,178,99,dark,true);
            Ink("17 日   /   凭 票 兑 换",86,428,356,31,dark);
        }else if(i==42||i==43){
            Fill(i==42?0xffec7d:0x9aebed,0,0,512,512);
            Fill(i==42?0xffda62:0x57c0bc,0,0,512,87);
            Ink(i==42?"今天也":"不要替",65,130,369,68,dark,true);
            Ink(i==42?"辛苦了":"我签字",65,235,369,68,dark,true);
            Rule(red,48,342,427,328,7);
            Ink("04.17",270,377,142,36,red);
        }else if(i==44){
            Fill(lav,0,0,512,512);
            Fill(blue,0,0,512,105);
            Ink("临时工牌",42,36,421,45,W,true);
            Ink("08",35,151,211,163,dark,true);
            Ink("实习生",278,212,199,55,dark);
            Bars(37,383,422,65);
        }else if(i==45){
            Fill(cream,0,0,512,512);Fill(0xee493c,0,0,512,81);
            Ink("待办",90,125,320,126,dark,true);Bars(85,389,322,53);
            Ink("今日  /  0417",97,298,342,37,dark);
        }else if(i==46) {
            Fill(cream,0,0,512,512);Ink("¥",103,110,308,295,dark,true);
        }else if(i==47) {
            Bars(45,98,414,289);Ink("0417  -  08  -  04",61,411,377,38,dark,true);
        }else{
            Fill(0x080808,0,0,512,512);
            string[] sign={"向上晋升","接手工作","请退回","缺一人","加急件","已签名","请审核","代  办","复印室","办公大厅","人事处","财务室","登记处","签字层","安全出口","禁止通行"};
            Ink(sign[i-48],72,129,368,233,W,true);
            Fill(W,33,38,446,15);Fill(W,33,453,446,15);
        }
    }
    static void Main(string[] argv){
        type.AddFontFile(Path.GetFullPath(argv[0]));body=type.Families[0];
        Directory.CreateDirectory(argv[1]);
        using(Bitmap atlas=new Bitmap(4096,4096,PixelFormat.Format24bppRgb)){
            using(g=Graphics.FromImage(atlas)){
                g.Clear(Color.White);
                g.SmoothingMode=SmoothingMode.AntiAlias;
                for(int i=0;i<64;i++){
                    var restore=g.Save();g.TranslateTransform((i%8)*512,(i/8)*512);g.SetClip(new Rectangle(0,0,512,512));
                    if(i==0){}else if(i<=12) Cover(i-1);
                    else if(i<=24){
                        // A spine has a long, narrow projection. Keep close to
                        // square texels so its characters survive trilinear mips.
                        Fill(0x080808,0,0,512,512);
                        g.TranslateTransform(0,208);g.ScaleTransform(1,.1875f);Spine(i-13);
                    }else if(i<=29)Page(i-25);
                    else if(i==30)Edge();else if(i==31)Ruler();else if(i<40)Seal(i-32);else Odds(i);
                    g.Restore(restore);
                }
            }
            atlas.Save(Path.Combine(argv[1],"T_OfficeInk.png"),ImageFormat.Png);
        }
    }
}
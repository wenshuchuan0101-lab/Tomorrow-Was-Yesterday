// Original printed artwork used by the office scenery. No games, photos or videos
// are input to this build. Typeset on demand with the editor's bundled CJK font.
using System;
using System.IO;
using System.Drawing;
using System.Drawing.Text;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.Collections.Generic;
class ShiftPlates {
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
    const int ruby=0xfd6245, white=0xffefda, pine=0x153544, sea=0x28beb3,berry=0x812945, honey=0xffbd3f, charcoal=0x151122, deep=0x322041;
    static readonly string[] names={"退回","早班","中班","夜班","空班","考勤","签收","代办"};
    static readonly string[] clock={"08","06","14","22","00","17","04","17"};
    static readonly int[] colors={0xffab22,0x158bae,0xe34c69,0x7b51d8,0x23a591,pine,ruby,berry};
    static void Sun(int x,int y,int r,int tone,int phase){
        if(phase==0) {
            for(int j=0;j<12;j++){
                var h=g.Save();g.TranslateTransform(x,y);g.RotateTransform(j*30);
                Fill(tone,-r*.1f,r*.84f,.2f*r,.27f*r);g.Restore(h);
            }
            Disc(tone,x,y,r*.62f);
        }
        if(phase==1){
            for(int i=0;i<7;i++){
                var h=g.Save();g.TranslateTransform(x,y);g.RotateTransform(i*30);
                Fill(tone,-r*1.13f,-r*.08f,.29f*r,.16f*r);g.Restore(h);
            }
            g.FillPie(ColorOf(tone),x-r*.69f,y-r*.69f,r*1.38f,r*1.38f,180,180);
            Fill(tone,x-r*1.08f,y+r*.17f,r*2.16f,r*.105f);
            Fill(tone,x-r*.7f,y+r*.45f,r*1.4f,r*.111f);
        }
        if(phase==2){
            using(GraphicsPath q=new GraphicsPath()){
                q.AddArc(x-r,y-r,2*r,2*r,-51,287);
                q.AddBezier(new PointF(x-r*.56f,y-r*.83f),new PointF(x-r*.7f,y+r*.4f),new PointF(x+r*.43f,y+r*.46f),new PointF(x+r*.64f,y-r*.76f));
                g.FillPath(ColorOf(tone),q);
            }
            Disc(tone,x+r*.06f,y-r*.47f,r*.16f);
        }
    }
    static void Cap(int i){
        int sign=colors[i&7],n=i&7;
        Fill(sign,0,0,512,512);
        Fill(pine,0,0,512,37);
        Ink("04   .   17",56,60,104,26,white,true);
        Ink(clock[n],368,58,79,45,white,true);
        if(n==0){
            Fill(white,67,185,380,130);Fill(sign,101,204,296,91);
            Ink("08",169,211,177,74,white,true);
        }else Sun(251,196,84,white,(n+2)%3);
        Ink(names[n],113,317,286,115,white,true);
        Rule(white,40,468,472,468,6);
    }
    static void Big(int i){
        string[] words={"一个人","早 中 夜","替 班","长 期","自 愿","一 人 三 班","一 工 多 岗","全 年 无 休","出勤记录","工时结算","晋升评审","待办事项","考勤管理","人 事 科","总 务 部","回  收"};
        Fill(0x030303,0,0,512,512);
        Fill(white,28,35,452,13);Fill(white,28,464,452,13);
        Ink(words[i],48,98,418,276,white,true);
        Ink("0417    /    08",51,407,189,32,white);
        for(int x=313;x<482;x+=21)Fill(white,x,407,13,34);
    }
    static void Card(int i){
        int n=i&3,col=colors[n],paper=i%2==0?0xfff5df:0xffded0;
        Fill(paper,0,0,512,512);
        Fill(col,0,0,512,84);Ink("轮 班 卡",42,21,170,45,white,true);
        Ink("No.  0417",329,42,139,21,white,true);
        for(int j=0;j<8;j++){
            int x=j*49+61;
            Fill(col,x-6,111,37,22);
            Fill(0xd9b591,x-6,167,37,136);
            for(int k=0;k<5;k++){
                Fill((i+j+k)%5==0?ruby:0xffeddb,x,173+k*27,24,14);
            }
            Fill(pine,x,429,19,39);
        }
        Fill(col,24,332,461,72);Ink("姓名    林 遥",43,347,190,37,white,true);
        Ink(clock[n]+". 00",314,352,133,29,white,true);
    }
    static void Dial(){
        Fill(0xb54342,0,0,512,512);
        int x=256,y=256;
        Disc(white,x,y,243);Ring(pine,x,y,228,6);
        for(int n=0;n<60;n++){
            var s=g.Save();g.TranslateTransform(256,256);g.RotateTransform(n*6);
            if(n%5!=0)Fill(berry,-2,202,5,17);else Fill(pine,-6,184,12,34);
            g.Restore(s);
            double a=Math.PI*2*n/60;
            if(n%5==0)Ink((n==0?12:n/5).ToString("00"),236+(float)Math.Sin(a)*151,232-(float)Math.Cos(a)*151,40,43,pine,true);
        }
        Ring(honey,x,y,109,8);
    }
    static void Main(string[] a){
        type.AddFontFile(Path.GetFullPath(a[0]));body=type.Families[0];
        using(Bitmap atlas=new Bitmap(2048,2048,PixelFormat.Format24bppRgb)){
            using(g=Graphics.FromImage(atlas)){
                g.Clear(Color.White);g.SmoothingMode=SmoothingMode.AntiAlias;
                for(int i=0;i<64;i++){
                    var s=g.Save();g.TranslateTransform((i%8)*256,(i/8)*256);g.ScaleTransform(.5f,.5f);
                    g.SetClip(new Rectangle(0,0,512,512));
                    if(i==0){}else if(i<=16)Big(i-1);
                    else if(i<=24) {
                        Fill(0x030303,0,0,512,512);
                        Ink((i-17).ToString("00"),60,60,392,392,white,true);
                    }else if(i<33)Cap(i-25);
                    else if(i<37)Card(i-33);
                    else if(i==37)Dial();
                    else if(i==38) {
                        Fill(0x932742,0,0,512,512);
                        for(int h=0;h<16;h++)Rule(h%3==0?0xf4725f:0xc4565c,h*32,0,h*32+80,512,h%3==0?12:5);
                    }else if(i==39){
                        Fill(deep,0,0,512,512);Ink("0417",71,71,370,370,honey,true);
                    }else if(i>=40&&i<=42) {
                        Fill(colors[i-39],0,0,512,512);Sun(256,256,166,white,i-40);
                    }else if(i==43){
                        Fill(honey,0,0,512,512);Ink("08",94,94,324,324,pine,true);
                    }else if(i==44) {
                        Fill(white,0,0,512,512);Fill(pine,0,0,512,115);Ink("08",43,159,299,221,0xf06336,true);
                    }else if(i>=48) {
                        Fill(0x020202,0,0,512,512);Ink((i-47).ToString("00"),111,114,290,284,white,true);
                    }
                    g.Restore(s);
                }
            }
            atlas.Save(Path.Combine(a[1],"T_ShiftPlates.png"),ImageFormat.Png);
        }
    }
}

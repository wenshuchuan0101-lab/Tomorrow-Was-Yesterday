// Original printed artwork used by the office scenery. No games, photos or videos
// are input to this build. Typeset on demand with the editor's bundled CJK font.
using System;
using System.IO;
using System.Drawing;
using System.Drawing.Text;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.Collections.Generic;
class Margins {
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
    static int fennel=0x478591, mist=0xf6e9c9,lead=0x31516b, sienna=0xa54546;
    static void Row(string c,float x,float y,float z,int ink,int extra=0){
        float w=z*(c.Length+.09f*extra);Ink(c,x,y,w,z,ink,true);
    }
    static void Grid(int x,int y,int w,int h,int rows,int cols,int v){
        for(int j=0;j<=cols;j++) Rule(v,x+j*w/cols,y,x+j*w/cols,y+h,3);
        for(int j=0;j<=rows;j++) Rule(v,x,y+j*h/rows,x+w,y+j*h/rows,3);
    }
    static void Label(int p,string title,string num,int c){
        Fill(p,0,0,1024,1024);
        Rule(c,66,77,950,77,6);Reach(100,146,.68f,c);
        Ink(title,161,118,title.Length*55,53,c,true);
        Ink(num,740,127,198,34,c,true);Rule(c,66,227,950,227,3);
        Rule(c,66,910,950,910,6);
        for(int k=0;k<14;k++)Fill(c,672+k*19,943,(k*41)%10+4,24);
        Ink("明日事务",67,942,137,26,c,true);
    }
    static void Compass(int c,int x,int y,int r,int mark){
        Ring(c,x,y,r,3);Ring(c,x,y,r*.83f,2);
        for(int k=0;k<8;k++){
            double t=k*Math.PI/4;float a=(float)Math.Cos(t),b=(float)Math.Sin(t);
            Path(c,x-r*.22f*a,y-r*.22f*b,x-r*b,y+r*a,x+r*.22f*a,y+r*.22f*b);
        }
        Disc(mark,x,y,r*.25f);
    }
    static void Tide(){
        Fill(paper,0,0,1024,1024);
        for(int i=0;i<30;i++){
            int h=268+i*6;Rule(0xe3c9a1,100,h,924,h,1);
        }
        for(int j=0;j<3;j++){
            double f=1+j*.05;
            for(int i=0;i<165;i++){
                double t=i*Math.PI*2/165;float r=(float)((322+47*Math.Sin(7*t)+31*Math.Cos(3*t)+17*Math.Cos(12*t+.2))*f);
                int x=512+(int)(r*Math.Cos(t)),y=512+(int)(r*Math.Sin(t));
                Disc(j==0?0xbd6d3b:j==1?0xe9c383:0xeace91,x,y,7-j*2);
            }
        }
        Fill(0xb5ded1,307,285,410,454);
        Path(juniper,260,576,326,465,433,443,454,538,521,557,532,641,390,702,316,640);
        Path(sea,265,568,326,465,444,456,478,563,419,639,315,615);
        Disc(yolk,611,400,127);
        for(int i=0;i<3;i++)Rule(juniper,547+10*i,651+i*20,688-i*20,651+i*20,6);
        Gls(523,365,48,lead);
        Gls(640,307,26,lead);
        Compass(lead,633,559,65,scarlet);
        Ink("东堤",417,723,188,76,juniper,true);
    }
    static void Logbook(bool open){
        int c=0x194760,light=paper;
        if(!open) {
            Fill(juniper,0,0,1024,1024);Fill(0x194254,0,0,135,1024);Rule(yolk,155,0,155,1024,9);
            Round(0x194254,240,189,698,353,12);Round(light,253,201,672,324,7);
            Ink("物品借用簿",301,294,577,111,c,true);
            Rule(c,298,450,881,450,6);
            Ink("明日事务    /    传达室",375,844,442,49,biscuit,true);Reach(584,700,1.24f,biscuit);
            return;
        }
        Label(light,"借用记录","08   /   17",c);
        Grid(76,261,865,600,5,3,lead);
        string[,] t={{"物品","经手人","归还"},{"订书机","周  蔚","周三"},{"工位钥匙","小满","周五"},{"半天假","林遥",""},{"工号","林遥",""}};
        for(int i=0;i<5;i++)for(int j=0;j<3;j++){
            string h=t[i,j];if(h=="")continue;
            Ink(h,113+288*j,301+119*i,191,50,i>=3?0x1c6faa:c,true);
        }
        Rule(0xca5742,680,838,895,838,7);Rule(0xca5742,680,715,895,715,7);
    }
    static void Soup(){
        Fill(0xf0d4a7,0,0,1024,1024);
        for(int y=64;y<1024;y+=96)for(int x=64;x<1024;x+=96)Disc(0xd9af82,x,y,13);
        Disc(scarlet,512,512,422);Ring(paper,512,512,387,8);
        Ink("东堤面馆",250,340,524,122,paper,true);
        for(int i=0;i<5;i++) {
            Rule(yolk,395+66*i,540,333+66*i,690,22);
            Disc(yolk,395+66*i,540,11);Disc(yolk,333+66*i,690,11);
        }
        Row("夜间送餐",377,758,63,paper);
    }
    static void Half(bool back){
        if(!back){
            Fill(0xffdf77,0,0,1024,1024);Fill(0xedab47,0,0,1024,98);
            Ink("周组长",108,176,411,92,sienna,true);
            Ink("帮她也填一份",115,393,762,106,slate,true);
            Ink("一起交上来",121,560,655,103,slate,true);
            Rule(sienna,679,815,914,815,9);Row("严",755,711,78,sienna);
            return;
        }
        Label(paper,"延长工时申请","附表  05",lead);
        Ink("申请人",101,361,235,74,slate,true);
        Rule(slate,373,445,886,445,4);
        Fill(0xffde63,46,611,925,201);
        Ink("让她自己填吧。",104,665,774,93,azure,true);
    }
    static void Bus(){
        Fill(0xe1efdc,0,0,1024,1024);
        for(int i=0;i<25;i++){
            Rule(paper,4,300+i*39,1008,103+i*39,17);
            Rule(paper,i*48-15,263,i*48+69,1008,21);
        }
        Path(0x4bb3c4,0,872,391,881,516,746,777,613,825,259,1024,217,1024,1024,0,1024);
        for(int j=0;j<8;j++)Rule(0x92dacc,697+17*j,742+24*j,921,731+24*j,7);
        Fill(juniper,0,0,1024,214);Ink("末班车",68,58,340,94,paper,true);
        Ink("06   17",693,74,265,67,biscuit,true);
        int[] X={149,262,490,603,732},Y={706,542,542,430,430};
        for(int i=1;i<5;i++)Rule(scarlet,X[i-1],Y[i-1],X[i],Y[i],34);
        for(int i=0;i<5;i++){Disc(scarlet,X[i],Y[i],39);Disc(paper,X[i],Y[i],24);}
        Ink("公司",119,763,137,54,slate,true);Ink("东堤",639,284,131,62,juniper,true);Gls(911,490,47,paper);Gls(944,407,31,paper);
        Compass(slate,139,359,84,scarlet);
    }
    static void TimeSlip(){
        Label(paper,"考勤更正","工号  07",juniper);
        Ink("签退时间",126,295,270,56,slate,true);
        Ink("18 00",129,431,469,117,lead,true);
        Rule(scarlet,124,558,602,410,13);Ink("+ 06",669,426,212,73,scarlet,true);
        Rule(juniper,96,622,913,622,4);
        Ink("让最后一个人也能赶上车。",92,710,821,57,azure,true);
    }
    static void Clock(){
        Fill(paper,0,0,1024,1024);Disc(0xfff2d7,512,512,485);
        for(int i=0;i<60;i++){
            double a=i*Math.PI/30.0;float c=(float)Math.Sin(a),s=-(float)Math.Cos(a);int r=i%5==0?406:440;
            Rule(i%5==0?slate:0x7e7970,512+c*r,512+s*r,512+c*461,512+s*461,i%5==0?15:6);
            if(i%5==0){
                string val=(i==0?12:i/5).ToString();
                int w=val.Length*48;
                Ink(val,512+c*340-w*.5f,473+s*340,w,78,night,true);
            }
        }
        Reach(512,339,.8f,sienna);Ink("明日事务",390,679,244,44,slate,true);
    }
    static void HighRise(){
        Fill(0xffc844,0,0,1024,1024);Disc(0xffe7ad,748,408,447);
        for(int j=0;j<3;j++){
            int row=j==2?0x2e465e:j==1?0x2b8198:0x78b5be;
            for(int i=0;i<14;i++){
                int x=i*81-51+j*11,y=354+j*150+(i*77)%141;
                Fill(row,x,y,78,900);
                for(int a=0;a<7;a++)if((i+a+j)%4==0)Fill(biscuit,x+9,y+a*21+9,28,11);
            }
        }
        for(int i=0;i<8;i++){
            int x=326+83*i,y=956-81*i;
            Path(0x273850,x,y,x+64,y+4,x+64,y+570,x,y+570);
            Path(sienna,x-8,y,x+44,y,x+44,y+558,x-8,y+558);
            Path(scarlet,x-9,y+3,x+43,y+3,x+43,y+32,x-9,y+32);
            Path(paper,x-8,y-59,x+72,y-59,x+122,y-78,x+40,y-78);
            Rule(paper,x+20,y,x+20,y-66,14);
        }
        Ink("把今天",71,94,431,103,0x372947,true);Ink("再往上放一层",69,260,677,94,0x372947,true);
        Reach(116,878,1.21f,paper);Ink("明日事务",208,860,217,52,paper,true);
    }
    static void Photo(){
        Fill(paper,0,0,1024,1024);
        Bay(0,false);
        GraphicsState save=g.Save();g.TranslateTransform(0,512);
        Bay(1,false);
        // Coworkers on the last bus, viewed through the window.
        int[] hair={0x503141,0x7d3940,night};
        for(int i=0;i<3;i++){
            int x=222+i*207,y=257+((i*17)%31);
            Disc(hair[i],x,y,95);Disc(i==1?scarlet:0x227283,x,y+222,150);
            Round(peach,x-62,y-15,124,167,55);
            Disc(biscuit,x-15,y+6,68);
            g.FillPie(ColorOf(hair[i]),x-90,y-90,164,135,134,207);
            Disc(night,x+13,y+18,6);Disc(night,x-52,y+18,6);
            Rule(sienna,x-23,y+43,x-6,y+41,5);
            if(i==0)Rule(peach,x+28,y-34,x+72,y-48,12);
            if(i==1){Disc(hair[i],x-65,y-77,38);Disc(hair[i],x+65,y-77,38);}
            if(i==2){Ring(night,x-52,y+18,22,6);Ring(night,x+13,y+18,22,6);}
        }
        g.Restore(save);
    }
    static void Small(){
        Fill(paper,0,0,1024,1024);
        Ring(azure,256,256,226,15);Ring(azure,256,256,197,7);
        Ink("已阅",113,189,283,126,azure,true);Tooth(azure,256,122,32);Tooth(azure,256,387,22);
        Fill(juniper,512,0,512,512);
        Ink("东堤",589,113,363,148,biscuit,true);Ink("06   17",594,317,345,84,paper,true);
        Fill(0xffdd9e,0,512,512,512);Ink("留给夜班",42,618,419,76,sienna,true);Ink("两份面",73,774,371,102,night,true);
        Fill(0xffebb7,512,512,512,512);
        Disc(scarlet,777,744,166);Gls(749,856,154,night);
    }
    static void Salary(int idx){
        if(idx==13){
            Label(paper,"档案转送","04   /   17",lead);
            Ink("自愿离职",74,296,448,93,slate,true);
            Ink("原始工号    0417",79,470,467,45,juniper,true);
            Ink("转 送    17  次",79,557,454,46,scarlet,true);
            Rule(lead,75,730,918,730,3);Ink("本人签字",77,790,208,40,slate,true);
            Rule(lead,328,831,901,831,3);
        }else if(idx==14){
            Label(paper,"薪资结算","账  04 17",juniper);
            Grid(78,304,843,426,4,2,lead);
            string[] lhs={"实习津贴","代班工资","复核费用","主管津贴"};
            for(int i=0;i<4;i++){
                Ink(lhs[i],134,330+i*107,264,53,slate,true);
                Ink("0417",580,330+i*107,164,51,sienna,true);
            }
            Ink("姓名",129,804,117,53,slate,true);Fill(0xded5bb,334,783,587,74);
            for(int i=0;i<7;i++)Rule(paper,332+i*3,800+i*7,909-i*4,798+i*8,4);
        }else{
            Fill(0xffdd80,0,0,1024,1024);Fill(0xf9af48,0,0,1024,106);
            Gls(803,271,96,sienna);Ink("别补这个空。",95,418,820,147,slate,true);
            Ink("遥",784,799,86,81,azure,true);
        }
    }
    static void PrintTest(){
        Label(paper,"试印单","回执  17",lead);
        Grid(72,264,876,607,3,3,0xceb38e);
    }
    static void Main(string[] a){
        type.AddFontFile(System.IO.Path.GetFullPath(a[0]));body=type.Families[0];
        Png(a[1],"Margins",4096,4096,delegate{
            for(int i=0;i<16;i++){
                GraphicsState state=g.Save();g.TranslateTransform(i%4*1024,i/4*1024);
                g.SetClip(new Rectangle(0,0,1024,1024));
                switch(i){
                    case 0:Tide();break;
                    case 1:case 2:Logbook(i==2);break;
                    case 3:Soup();break;
                    case 4:case 5:Half(i==5);break;
                    case 6:Bus();break;
                    case 7:PrintTest();break;
                    case 8:TimeSlip();break;
                    case 9:Clock();break;
                    case 10:HighRise();break;
                    case 11:Photo();break;
                    case 12:Small();break;
                    default:Salary(i);break;
                }
                g.Restore(state);
            }
        });
    }
}

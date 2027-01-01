#include "ShiftDraw.h"
#include "ShiftMenuLayout.h"
#include "ShiftOffice.h"
#include "ShiftGlance.h"
#include "ShiftScenery.h"
#include "GameFramework/PlayerController.h"
#include "LevelSequencePlayer.h"
#include "Framework/Application/SlateApplication.h"
#include "Rendering/SlateRenderer.h"
#include "Misc/CommandLine.h"
#define Z(T) FString(TEXT(T))
void FShiftDraw::City(double T)
{
    if(Game.Set&&Game.Set->SceneKey==716&&Game.Set->InkPass)return;
    // Layered paper window. The firm and its reflections form a giant card reader.
    Box(0,0,1600,900,0x9cb9c2);
    const int32 Colors[]={0x8eb1c4,0x9cbac4,0xb3c9c9,0xc3d0c7,0xf1d6ad,0xffcf9b,0xfbaa7c,0xef9369};
    for(int i=0;i<8;i++)
    {
        Box(0,95*i,1600,96,Colors[i]);
        for(int k=0;k<16&&i>0;k++)Box(0,95*i-52+k*3.25,1600,3.7,Colors[i],float(k)/16);
    }
    Oval(1112,336,208,208,0xffe6ad,.19f,80);
    Oval(1112,336,178,178,0xffeab5,.53f,72);
    Oval(1112,336,156,156,0xffe9b5,1,70);
    for(int i=0;i<14;i++)
    {
        float X=FMath::Fmod(i*371.f+T*(7+i%3),1970.)-224;
        double Y=49+(i*57)%387;
        Poly({{X,Y},{X+65,Y-8},{X+157,Y-4},{X+227,Y},{X+72,Y+5}},0xfff4da,.45f);
    }
    FRandomStream Rng(418);
    for(int Row=0;Row<3;Row++)
    {
        int Count=Row==0?29:Row==1?21:14;
        const int LaneWidth=1650/Count;
        for(int i=0;i<Count;i++)
        {
            int W=LaneWidth+Rng.RandRange(-11,8);
            double X=i*LaneWidth-10+FMath::Cos(T*.09+Row)*Row*3;
            double Y=Row*85+Rng.RandRange(257,540)+72*(i%3)-FMath::Abs(X-1120)*.1;
            const uint32 Lane[]={0xcc958a,0x976a72,0x4b4b60};
            Poly({{X,Y},{X+W*.74,Y-7},{X+W,Y+2},{X+W,870},{X,870}},Lane[Row]);
            Poly({{X+W*.65,Y-6},{X+W,Y+2},{X+W,863},{X+W*.65,856}},0x292f4b,.27f);
            for(int j=1;j<8;j++)if(!Rng.RandRange(0,2)) Box(X+W*.15,Y+j*25,W*.28,7,0xffcd93,.82f);
            if(i%3==0)Box(X+W*.46,Y-30,2,30,Lane[Row]);
        }
    }
    // Central tower has an open slit and the same curved arches as the hanging.
    Poly({{856,893},{884,263},{1032,222},{1052,894}},0x283649);
    Poly({{1032,222},{1184,269},{1213,892},{1052,894}},0x455067);
    Poly({{875,272},{1030,210},{1188,262},{1185,276},{1033,231},{875,286}},0x323a50);
    for(int k=0;k<4;k++)
    {
        Box(959+14*k,174-k*16,3,77,0x293747);
        Box(964+14*k,173-k*16,5,5,0xf16752);
    }
    for(int J=0;J<14;J++)
    {
        double A=276+J*39,B=241+J*41;
        for(int i=0;i<6;i++)
        {
            double U=i/6.,V=U+.137;
            double L=884-J*1.7;
            double X1=FMath::Lerp(L,1032.+J*1.28,U),X2=FMath::Lerp(L,1032.+J*1.28,V);
            double Y1=FMath::Lerp(A,B,U),Y2=FMath::Lerp(A,B,V);
            bool Hot=(i*5+J*17)%11<2;
            Poly({{X1,Y1},{X2,Y2},{X2,Y2+20},{X1,Y1+19}},Hot?0xf8b371:0x3c5362);
            double M=1039+J*1.18+i*24,Y=B+i*6;
            Poly({{M,Y},{M+18,Y+5},{M+18,Y+26},{M,Y+21}},(i+3*J)%6<2?0xffcd85:0x263547);
        }
        Rule(884-J*2,A-4,1031+J*1.2,B-4,0x15283b,4);
    }
    Box(1424,0,12,897,0x222d3c);Box(1436,0,8,900,0x835357);
    Box(1540,0,60,900,0x21303f);Box(1526,0,14,900,0x423c4e);
    for(int j=0;j<4;j++)
        Poly({{610.,j*28.-45},{1541,j*38.-21},{1541,j*38.-10},{610.,j*28.-32}},0x252e40,.91f);
    Rule(1488,100,1488,278,0x33313c,2.5f);Oval(1488,282,6,12,0x343749);
    Bird(1118+23*FMath::Sin(.44*T),218+7*FMath::Cos(T),.87,T*2.5);
    Bird(1261+22*FMath::Sin(.44*T+.6),267+11*FMath::Sin(T*.88),.62,T*2.7+.42);
    // Foreground files, thread, a card and a warm strip across the desk.
    Poly({{554,805},{1600,709},{1600,900},{490,900}},0x242a41);
    Poly({{586,818},{1446,736},{1270,900},{688,900}},0xba705e);
    Poly({{1150,788},{1512,736},{1390,894},{1004,900}},0xe79968);
    for(int i=0;i<4;i++)
    {
        double X=698+i*3,Y=762-i*14;
        Poly({{X,Y},{X+228,Y-37},{X+371,Y+24},{X+166,Y+66}},i==3?0xe4ae73:0xf6e2be);
        Poly({{X,Y},{X+166,Y+66},{X+166,Y+78},{X,Y+11}},0x77616a);
        Poly({{X+166,Y+66},{X+371,Y+24},{X+371,Y+33},{X+166,Y+78}},0xb2917b);
    }
    Bird(918,711,1.52,.17,0xffebbc,0xdf8052);
    Rect(1376,603,135,85,39,0x152335);
    Rect(1371,620,118,54,31,0xe0ab79);
    Poly({{1284,589},{1439,589},{1421,776},{1309,784}},0x2b3948);
    Poly({{1285,595},{1353,599},{1358,782},{1307,779}},0x3b5660);
    Oval(1361,594,78,16,0xffd095);
    Oval(1361,594,70,11,0x51333a);
    for(int i=0;i<3;i++)
    {
        double Last=0;
        for(int j=0;j<16;j++)
        {
            double Move=7*FMath::Sin(T*1.12+j*.45+i*.6);
            Rule(1325+30*i+Last,568-j*6,1325+30*i+Move,562-j*6,0xffefce,2.4f,float(16-j)*.021f);Last=Move;
        }
    }
}
void FShiftDraw::Logo()
{
    double T=Game.UIClock;
    City(T);
    // Keep the city in the original full viewport. The title is printed on
    // one feathered, warm translucent sheet. There is no second city pass.
    float Sheet=.329f;
#if !UE_BUILD_SHIPPING
    if(Game.IsTest&&FParse::Value(FCommandLine::Get(),TEXT("ReviewVellum="),Sheet))
        Sheet=FMath::Clamp(Sheet,.0f,.35f);
#endif
    TArray<FSlateVertex> PaperEdge;
    TArray<SlateIndex> Faces;
    auto Strip=[&](double X,double X2,float Opacity)
    {
        const auto Color=Ink(0xffefcf,Opacity*Sheet).ToFColorSRGB();
        int i=PaperEdge.Num();
        for(int j=0;j<2;j++)
            PaperEdge.Add(FSlateVertex::Make<ESlateVertexRounding::Disabled>(Geo.GetAccumulatedRenderTransform(),
                FVector2f(Pt(j?X2:X,900*j)),FVector2f(.5f,.5f),Color));
        if(i)
        {
            Faces.Add(i-2);Faces.Add(i);Faces.Add(i+1);
            Faces.Add(i-2);Faces.Add(i+1);Faces.Add(i-1);
        }
    };
    Strip(0,0,1.f);Strip(580,529,.99f);Strip(619,556,.90f);Strip(665,586,.53f);
    Strip(707,622,.13f);Strip(757,667,0.f);
    auto White=FSlateApplication::Get().GetRenderer()->GetResourceHandle(*Paper);
    FSlateDrawElement::MakeCustomVerts(Out,Layer++,White,PaperEdge,Faces,nullptr,0,0);
    Haze(296,202,301,172,Sheet*.59f,0xfff6e3);
    Haze(250,534,246,242,Sheet*.38f,0xffeed2);
    Word(Z("实习生007"),109,123,82,0x102939,0,true,1,465);
    Word(Z("I N T E R N       0 0 7"),118,252,18,0x183846,0,true,1,430);
    const TCHAR* Items[]={TEXT("开始游戏"),TEXT("继续游戏"),TEXT("章节选择"),TEXT("设置"),TEXT("退出游戏")};
    const bool Saved=Game.HasFile();
    for(int i=0;i<5;i++)
    {
        const auto [X,Y,W,H]=ShiftMenu::Bounds(EPage::Main,i);
        const bool Enabled=ShiftMenu::Enabled(EPage::Main,i,Saved);
        const bool Over=Enabled&&Region(i,X,Y,W,H);
        const bool Hot=Enabled&&Game.Cursor==i;
        const bool Pressed=Over&&Game.MenuPress&&Game.Selected==i;

        // Only the fill is translucent. Keep the typography crisp over the moving train.
        Rect(X,Y,W,H,9,Hot?0x0c3946:0xfff4df,Hot?(Pressed?.80f:Over?.71f:.65f):Enabled?.21f:.10f);
        Word(Items[i],X+25,Y+10,28,Hot?0xfffaeb:Enabled?0x0c2432:0x49535a,0,Hot);
        if(i==1&&Saved)
            Word(FString::Printf(TEXT("第 %d 章"),Game.Save->Current.Chapter),X+(Hot?W-68:W-24),Y+18,17,Hot?0xfff1d9:0x102639,2);
        if(Hot)
            Poly({{X+353,Y+23},{X+365,Y+31},{X+353,Y+39}},0xfff3d9,.91f);
    }
}
void FShiftDraw::Phone()
{
    const int Step=Game.R.Part;
    const float Time=Game.R.Time;
    auto Ramp=[](double A){double T=FMath::Clamp(A,0.,1.);return T*T*(3.-2.*T);};
    // These words stay in screen space. The clock, scratched name, letter,
    // ticket, origami and train all belong to the moving stage behind them.
    const double Y=134+(1-Ramp(Time*1.9))*52;
    if(!Game.Guided()&&Step<=2)
    {
        float A=Ramp((Time-(Step==0?3.8:Step==1?1.59:2.5))*2.8);
        if(A>.01)
        {
            Region(0,0,0,1600,900);
            Cue(TEXT("E"),800,794,19,false,A*.86f);
        }
    }
    if(Step<=2&&Game.Guided())
    {
        const double H=Step==0?548.:Step==1?404.:427.;
        const uint32 Ink0=0xfff5df, Ochre=0xffc569;
        Rect(79,Y,546,H,13,0x112b3e,.89f);
        Box(79,Y+26,6,49,0xff8e57);
        const TCHAR* Chapter[]={TEXT("04   /   17        遗 留 消 息"),TEXT("02   /   东 堤 线        单 程"),TEXT("03   /   入 职 日        天 晴")};
        Word(Chapter[Step],118,Y+30,21,Ochre,0,true);
        Rule(119,Y+85,585,Y+85,0x8e9b9d,1.2f);
        if(Step==0)
        {
            Word(Z("失联第十七天"),116,Y+104,45,Ink0,0,true);
            Word(Z("我收到了一份录用通知。"),119,Y+190,26,Ink0);
            Word(Z("从姐姐失踪的那家公司寄来。"),119,Y+237,26,Ink0);
            Rect(114,Y+312,478,186,9,0xffeccc);
            Word(Z("林遥      /      十七天前    23∶41"),135,Y+331,19,0x81533e,0,true);
            Word(Z("等我下班。车票还在吧？"),135,Y+380,24,0x16384c);
            Word(Z("明天一起去看海。"),135,Y+424,24,0x16384c);
        }
        else if(Step==1)
        {
            Word(Z("明早，东堤站见。"),116,Y+107,37,Ink0,0,true);
            Word(Z("她总把我们的车票折成燕子。"),119,Y+201,25,Ink0);
            Word(Z("左翅要短一点。她说，这样"),119,Y+252,25,Ink0);
            Word(Z("飞起来才会记得拐回来。"),119,Y+298,25,Ink0);
        }
        else
        {
            Word(Z("我来找我姐姐。"),116,Y+107,40,Ink0,0,true);
            Word(Z("应聘表上，只有一半是真的。"),119,Y+201,25,Ink0);
            Word(Z("在他们知道以前，"),119,Y+254,25,Ink0);
            Word(Z("我得像个好员工。"),119,Y+301,27,Ochre,0,true);
        }
        const TCHAR* Prompt[]={TEXT("E     翻看车票"),TEXT("E     拆开入职信"),TEXT("E     划掉她的名字，去报到")};
        Button(0,Prompt[Step],79,Y+H+18,Step==2?448:321,65,true);
    }
    if(Step==0)
    {
        const float A=1.-Ramp(Time*2.3);
        Box(0,0,1600,900,0x9cabc0,.56f*A);
        Haze(1063,257,1090,680,.53f*A,0xffdbaf);
        if(!Game.Guided())Game.DissolveScenery(*this,true);
    }
    else if(Step==3)
    {
        const float A=Ramp((Time-.92)*3.65);
        Box(0,0,1600,900,0xe7c89f,A);
        Haze(1000,598,1212,827,.45f*A,0xffebc3);
    }
}
void FShiftDraw::Settings()
{
    Deck(303,56,994,770,Z("职员偏好     /     设置"));
    const TCHAR* Tabs[]={TEXT("画面与镜头"),TEXT("声音"),TEXT("辅助")};
    for(int i=0;i<3;i++)Button(60+i,Tabs[i],351+305*i,145,288,52,Game.OptionTab==i);
    const int Count=Game.OptionTab==0?7:5;
    for(int i=0;i<Count;i++)
    {
        double Y=222+63*i;
        if(Game.Cursor==i)Rect(349,Y-5,890,56,4,0xe7d6b9);
        Word(Game.GetSetting(i),374,Y+4,24,0x243c4b,0,i==Game.Cursor);
        Button(20+i,TEXT("−"),763,Y,60,46);Button(30+i,TEXT("+"),1163,Y,60,46);
        Word(Game.GetOption(i),1002,Y+4,23,0x1f5655,1,true,1,282);
        if(Game.OptionTab==1)
        {
            float Level=FCString::Atof(*Game.GetOption(i))*.01f;
            Box(843,Y+44,297,3,0xd8b599);Box(843,Y+44,297*Level,3,0xc54e3b);
        }
        Box(353,Y+56,884,1,0xc9bca6);
    }
    const TCHAR* Help[]={TEXT("切换标签可按 Tab。编辑器中保持原窗口，显示设置在独立游戏应用。"),TEXT("对白音轨暂用通讯提示音，正式录音可直接替换。"),TEXT("F1 可临时开关详细引导。大字字幕不放大场景中的物品。")};
    Word(Help[Game.OptionTab],355,709,18,0x54676a,0,false,1,622);
    Button(59,TEXT("保存并返回"),1002,702,237,64,true);
}
void FShiftDraw::Journal()
{
    Deck(215,57,1170,766,Z("工位 08    /    私人调查记录"));
    Button(10,Z("线索"),258,148,164,52,Game.BookTab==0);
    Button(11,Z("对话"),442,148,165,52,Game.BookTab==1);
    Word(FString::Printf(TEXT("第 %d 章     %s"),Game.R.Chapter,*Game.Title()),1324,156,23,0x9e513f,2,true);
    Rect(256,218,1085,68,5,0x1f4750);
    Word(Game.Task(),280,234,22,0xffebcd,0,true,1,1033);
    const bool Lines=Game.BookTab==1;
    const int Count=Lines?8:5,Total=Lines?Game.R.Diary.Num():Game.R.Clues.Num();
    int Page=FMath::Clamp(Game.JournalPage,0,FMath::Max(0,(Total-1)/Count));
    bool HasObjects=false;
    for(int j=0;j<Count;j++)
    {
        int Idx=j+Page*Count;if(Idx>=Total)break;
        double Y=308+j*(Lines?49:78);
        if(!Lines)
        {
            FString Head,Text;
            Game.ClueText(Game.R.Clues[Idx]).Split(TEXT("|"),&Head,&Text);
            if(Margins::Revisitable(Game,Game.R.Clues[Idx]))
            {
                bool Pointed=Region(20+j,257,Y,1077,70);
                HasObjects=true;
                Rect(257,Y,1077,70,6,Pointed?0xeed49c:0xf2e3c0);
                Rect(267,Y+11,35,36,6,0x20565e);
                Word(FString::FromInt(j+1),284,Y+14,18,0xfff2c7,1,true);
            }
            else Word(FString::Printf(TEXT("%02d"),Idx+1),270,Y+13,18,0xb45948,0,true);
            Word(Head,319,Y+9,24,0x1c4249,0,true,1,201);
            Copy(Text,556,Y+4,764,29,20,0x384b50);
        }
        else Word(Game.R.Diary[Idx],276,Y+1,22,0x203e47,0,false,1,1045);
        Box(257,Y+(Lines?42:71),1077,1,0xcebda0);
    }
    if(!Total)Word(Z("还没有记录。"),799,438,25,0x566665,1);
    Button(12,Z("上一页"),266,731,147,52);Button(13,Z("下一页"),569,731,147,52);
    Word(FString::Printf(TEXT("%d  /  %d"),Page+1,FMath::Max(1,(Total+Count-1)/Count)),491,742,20,0x254454,1);
    if(HasObjects)Word(Z("点击金色记录，或按框内数字回看实物"),921,746,18,0x8d5038,1,true,1,375);
    Button(98,Z("合上记录"),1117,727,213,58,true);
}
#undef Z

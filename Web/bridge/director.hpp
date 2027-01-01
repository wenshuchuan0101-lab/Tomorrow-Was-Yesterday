#pragma once
struct FShiftRun{
 FSketchbook Sketch;
 FShiftStudy Study;
 TArray<FName> Clues,Diary,Flags;
 int Chapter=0,Part=0;
 float Time=0;
 FVector Robot{};
 bool Memo=false,Booted=false;
};
struct AShiftDirector {
 AShiftScenery* Set=nullptr;Options* Settings=&options;Ptr<Viewpoint> PC=&view;FShiftRun R;
 EPage Page=EPage::Play;TArray<int> Held;
 int DragNode=-1,StudyAction=0,request=-1;
 float MarkProgress=0,DragAmount=0,ActionClock=0,StudyCooldown=0;
 bool MouseHeld=false,MenuPress=false,needSave=false;
 FVector2D Pointer{800,450},PointerDown,Panel{1600,900};
 FString StudyTip;
 void StudySetup(){}void StudyDone(){}
 void Store(bool=false){needSave=true;}
 void RequestSave(float=.1f){needSave=true;}
 void OpenChapter(int c,bool restart=false){request=c;}
 void CloseEdition(){request=7;}
 bool Guided()const{return Settings->Assist;}
 bool AskedForHelp()const{return Settings->Assist||R.Sketch.Hint>0;}
 bool Memory()const{return request<0;}
 bool StoryReady()const{return true;}
 void Sound(FName name,float volume=.6,ESoundBus bus=ESoundBus::FX,float pitch=1.){sound(*name,volume,pitch);}
 void SetLighting(int,bool){}
 void SetCam(FVector eye,FRotator a,double f){
  view.eye=eye;view.dir=a;view.fov=f;
  lens(0,eye.X,eye.Y,eye.Z,a.Pitch,a.Yaw,a.Roll,f);
 }
 WorldTime* GetWorld(){return &world;}
 void DissolveScenery(FShiftDraw&,bool){}
};
AShiftDirector* active=nullptr;
int hitRegion=0;
bool FShiftDraw::Region(int code,double x,double y,double w,double h){
 auto p=active->Pointer;
 bool hit=p.X>=x&&p.X<=x+w&&p.Y>=y&&p.Y<=y+h;
 if(hit)hitRegion=code;
 return hit;
}

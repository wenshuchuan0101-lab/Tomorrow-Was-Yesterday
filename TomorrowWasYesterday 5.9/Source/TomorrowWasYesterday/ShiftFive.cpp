#include "ShiftDirector.h"
#include "ShiftBook.h"

// Today's routing has its own gamesave. Preserve the older title's save slots
// untouched. No director in this edition will enter an obsolete activity.
void AShiftDirector::UpgradeRecords()
{
    auto Compatible=[](const FShiftRun& R0)
    {
        if(R0.Version!=FShiftRun::CurrentVersion||R0.Chapter<1||R0.Chapter>6)return false;
        if(!R0.Study.Id.IsNone())return R0.Study.Id==Notebook::SceneId(R0.Chapter);
        return R0.Step==EShift::Envelope||R0.Step==EShift::Interview||R0.Step==EShift::Chair||
            R0.Step==EShift::Pocket||R0.Step>=EShift::Flight;
    };
    if(!Compatible(Save->Current)){Save=NewObject<UShiftSave>(this);return;}
    for(auto It=Save->Bookmarks.CreateIterator();It;++It)
        if(!Compatible(It.Value())||It.Key()!=It.Value().Chapter)It.RemoveCurrent();
}

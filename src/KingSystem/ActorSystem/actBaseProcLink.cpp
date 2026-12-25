// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actBaseProcLink.h"

#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "thread/seadThread.h"

namespace ksys::act {

void BaseProcLinkData::attach(BaseProc* proc) {
    mCS.lock();
    mProc = proc;
    mId = proc->mId;
    proc->mBaseProcLinkData = this;
    mCS.unlock();
}

void BaseProcLinkData::detach(BaseProc* proc) {
    [[maybe_unused]] const s32 priority =
        sead::ThreadMgr::instance()->getCurrentThread()->getPriority();

    mCS.lock();
    mProc = nullptr;
    mId = kInvalidId;
    proc->mBaseProcLinkData = nullptr;
    mCS.unlock();
}

void BaseProcLinkData::waitForLock() {
    mCS.lock();
    mCS.unlock();
}

bool BaseProcLinkDataMgr::acquireLink(BaseProc* proc) {
    mCS.lock();

    u32 idx = mIndex;
    for (u32 i = 0; i < kNumLinks; ++i) {
        if (idx == kNumLinks)
            idx = 0;
        BaseProcLinkData& data = getData(idx);
        ++idx;
        if (data.isFree()) {
            data.attach(proc);
            mIndex = idx;
            mCS.unlock();
            return true;
        }
    }

    for (u32 i = 0; i < kNumLinks; ++i)
        getData(i).waitForLock();

    mCS.unlock();
    return false;
}

BOTW_EXPORT(0x0378d864, &BaseProcLinkData::isFree);
BOTW_EXPORT(0x0378d918, &BaseProcLinkData::attach);
BOTW_EXPORT(0x0378d968, &BaseProcLinkData::detach);
BOTW_EXPORT(0x0378d9e0, &BaseProcLinkData::waitForLock);
BOTW_EXPORT(0x0378e0fc, &BaseProcLinkDataMgr::acquireLink);

} // namespace ksys::act

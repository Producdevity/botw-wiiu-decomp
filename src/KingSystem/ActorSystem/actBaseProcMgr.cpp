// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actBaseProcMgr.h"

#include "thread/seadThread.h"

namespace ksys::act {

bool BaseProcMgr::isHighPriorityThread() const {
    const auto* thread = sead::ThreadMgr::instance()->getCurrentThread();
    if (!thread)
        return false;

    const u32 id = thread->getId();
    if (thread->getPriority() != sead::Thread::getDefaultPriority())
        return false;

    return id == mMainThreadId || id == mWorkerThreadId1 || id == mWorkerThreadId2;
}

bool BaseProcMgr::isAccessingProcSafe(BaseProc* proc, BaseProc* other) const {
    [[maybe_unused]] const auto* thread = sead::ThreadMgr::instance()->getCurrentThread();

    if (!isHighPriorityThread())
        return true;

    if (mSkipAccessCheck != 0)
        return true;

    if (other) {
        if (other == proc)
            return true;
        if (other->getConnectedCalcChild() == proc)
            return true;
        if (other->getConnectedCalcParent() == proc)
            return true;
    }

    if (mIsPushingJobs == 0)
        return true;

    const u8 type = mJobType;
    if (mStatus != static_cast<u8>(Status::ProcessingActorJobs) || type == kInvalidJobType)
        return !proc->isInit();

    const auto* handler = proc->getJobHandler(type);
    if (!handler)
        return !proc->isInit();

    // A proc runs with the priority of its topmost parent that has a handler for this job type.
    // Procs with the current priority may be running on another thread right now.
    u8 priority = handler->getPriority();
    for (auto* parent = proc->getConnectedCalcParent(); parent;
         parent = parent->getConnectedCalcParent()) {
        if (const auto* parent_handler = parent->getJobHandler(type))
            priority = parent_handler->getPriority();
    }
    return mCurrentPriority != priority;
}

BOTW_EXPORT(0x0378f210, &BaseProcMgr::isHighPriorityThread);
BOTW_EXPORT(0x0378f2d4, &BaseProcMgr::isAccessingProcSafe);

} // namespace ksys::act

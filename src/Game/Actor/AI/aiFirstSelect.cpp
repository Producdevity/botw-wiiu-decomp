// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiFirstSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool FirstSelect::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bf64u, 0x1048bf68u, 0x100f62c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f62b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f62a0u>>(type);
}

void FirstSelect::leave_() {}

void FirstSelect::loadParams_() { getStaticParam(&mResetFromDemo_s, "ResetFromDemo"); }

bool FirstSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool FirstSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x0260acf0, &FirstSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0260aafc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0260abf0, &FirstSelect::leave_);
BOTW_EXPORT(0x0260abf4, &FirstSelect::loadParams_);

BOTW_EXPORT(0x0260adac, &FirstSelect::isFinished);
BOTW_EXPORT(0x0260ade8, &FirstSelect::isFailed);

} // namespace uking::ai

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEscapeOrWaitSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool EscapeOrWaitSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bf30u, 0x1048bf2cu, 0x100f5a68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f5a58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f5a48u>>(type);
}

bool EscapeOrWaitSelect::init_(sead::Heap* heap) { return true; }

void EscapeOrWaitSelect::leave_() {}

void EscapeOrWaitSelect::loadParams_() {
    getStaticParam(&mEscapeRange_s, "EscapeRange");
    getStaticParam(&mEscapeMoveDistMin_s, "EscapeMoveDistMin");
    getStaticParam(&mEscapeMoveDistMax_s, "EscapeMoveDistMax");
    getStaticParam(&mCheckBackAngle_s, "CheckBackAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool EscapeOrWaitSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool EscapeOrWaitSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x02609510, &EscapeOrWaitSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0260892c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02608980, &EscapeOrWaitSelect::init_);
BOTW_EXPORT(0x02608f58, &EscapeOrWaitSelect::leave_);
BOTW_EXPORT(0x02608f5c, &EscapeOrWaitSelect::loadParams_);

BOTW_EXPORT(0x026095cc, &EscapeOrWaitSelect::isFinished);
BOTW_EXPORT(0x02609608, &EscapeOrWaitSelect::isFailed);

} // namespace uking::ai

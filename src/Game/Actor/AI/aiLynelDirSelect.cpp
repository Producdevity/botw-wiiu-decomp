// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelDirSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void LynelDirSelect::loadParams_() {
    getStaticParam(&mBasePosOffsetFront_s, "BasePosOffsetFront");
    getStaticParam(&mBasePosOffsetBack_s, "BasePosOffsetBack");
    getStaticParam(&mFrontAngle_s, "FrontAngle");
    getStaticParam(&mBackAngle_s, "BackAngle");
    getStaticParam(&mIsCheckOnlyXZ_s, "IsCheckOnlyXZ");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LynelDirSelect::init_(sead::Heap* heap) { return true; }

void LynelDirSelect::leave_() {}

bool LynelDirSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cad8u, 0x1048cad4u, 0x10121db8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10121da8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10121d98u>>(type);
}

bool LynelDirSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool LynelDirSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x027415f0, &LynelDirSelect::loadParams_);

BOTW_EXPORT(0x02741014, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02741068, &LynelDirSelect::init_);
BOTW_EXPORT(0x027415ec, &LynelDirSelect::leave_);
BOTW_EXPORT(0x02741d10, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02741d58, &LynelDirSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02741e14, &LynelDirSelect::isFinished);

BOTW_EXPORT(0x02741e50, &LynelDirSelect::isFailed);

} // namespace uking::ai

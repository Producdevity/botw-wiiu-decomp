#include "Game/Actor/AI/aiSubsAngleSelect.h"

namespace uking::ai {

bool SubsAngleSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dd00u, 0x1048dcfcu, 0x101607b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101607a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10160798u>>(type);
}

bool SubsAngleSelect::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool SubsAngleSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool SubsAngleSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

void SubsAngleSelect::loadParams_() {
    getStaticParam(&mSubsAngle_s, "SubsAngle");
    getStaticParam(&mCheckOnce_s, "CheckOnce");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mYRotOnly_s, "YRotOnly");
}

BOTW_EXPORT(0x02905edc, &SubsAngleSelect::loadParams_);
BOTW_EXPORT(0x02905838, (&constructAiZero<SubsAngleSelect, kAiCtor, 0x10160860u>));
BOTW_EXPORT(0x029058c8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x029065a4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029065e0, &aiPostLeave);
BOTW_EXPORT(0x029065ec, &SubsAngleSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x029066a8, &SubsAngleSelect::isChangeable);
BOTW_EXPORT(0x029066e4, &SubsAngleSelect::isFinished);

BOTW_EXPORT(0x02906720, &SubsAngleSelect::isFailed);

} // namespace uking::ai

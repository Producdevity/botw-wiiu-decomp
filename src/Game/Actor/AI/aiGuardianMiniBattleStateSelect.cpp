// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMiniBattleStateSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool GuardianMiniBattleStateSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c45cu, 0x1048c460u, 0x10108840u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10108830u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10108820u>>(type);
}

void GuardianMiniBattleStateSelect::leave_() {}

void GuardianMiniBattleStateSelect::loadParams_() {
    getStaticParam(&mSecondLifeRatio_s, "SecondLifeRatio");
    getStaticParam(&mFinalLifeRatio_s, "FinalLifeRatio");
    getStaticParam(&mIsEnterOnly_s, "IsEnterOnly");
}

bool GuardianMiniBattleStateSelect::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool GuardianMiniBattleStateSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

bool GuardianMiniBattleStateSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

BOTW_EXPORT(0x02682804, &GuardianMiniBattleStateSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02682324, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02682694, &GuardianMiniBattleStateSelect::leave_);
BOTW_EXPORT(0x02682698, &GuardianMiniBattleStateSelect::loadParams_);

BOTW_EXPORT(0x026828c0, &GuardianMiniBattleStateSelect::isChangeable);
BOTW_EXPORT(0x026828fc, &GuardianMiniBattleStateSelect::isFailed);
BOTW_EXPORT(0x02682938, &GuardianMiniBattleStateSelect::isFinished);

BOTW_EXPORT(0x02682298, (&constructAiZero<GuardianMiniBattleStateSelect, kAiCtor, 0x101088ecu>));

} // namespace uking::ai

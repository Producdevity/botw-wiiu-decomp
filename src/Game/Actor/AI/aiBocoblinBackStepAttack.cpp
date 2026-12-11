#include "Game/Actor/AI/aiBocoblinBackStepAttack.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void BocoblinBackStepAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const u32 roll = randomU32(globalRandom(), 100u);
    if (static_cast<s32>(roll) < static_cast<s32>(*rawPtr(mAttackRate_s))) {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x100d508cu>("バックステップアタック"));
        botw::abi::call<void>(0x02516420u, this, key.ptr());
    } else {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x100d50b0u>("バックステップ"));
        botw::abi::call<void>(0x02516420u, this, key.ptr());
    }
}

bool BocoblinBackStepAttack::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool BocoblinBackStepAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b654u, 0x1048b658u, 0x100d5058u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d5048u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d5038u>>(type);
}

bool BocoblinBackStepAttack::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

void BocoblinBackStepAttack::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mAttackRate_s, "AttackPer");
}

BOTW_EXPORT(0x025160b4, (&constructAiZero<BocoblinBackStepAttack, kAiCtor, 0x100d50d4u>));
BOTW_EXPORT(0x02516124, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02516178, &BocoblinBackStepAttack::isChangeable);
BOTW_EXPORT(0x025161b4, &BocoblinBackStepAttack::loadParams_);
BOTW_EXPORT(0x02516500, &BocoblinBackStepAttack::enter_);
BOTW_EXPORT(0x02516e0c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02516e48, &aiPostLeave);
BOTW_EXPORT(0x02516e54, &BocoblinBackStepAttack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02516f10, &BocoblinBackStepAttack::isFinished);

} // namespace uking::ai

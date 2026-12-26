// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelCloseBattle.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void LynelCloseBattle::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getStaticParam(&mBackAngleAction_s, "BackAngleAction");
    getStaticParam(&mBackAngle_s, "BackAngle");
    getAITreeVariable(&mLynelAIFlags_a, "LynelAIFlags");
}

bool LynelCloseBattle::init_(sead::Heap* heap) { return true; }

void LynelCloseBattle::leave_() { botw::abi::call<void>(0x02596e60u, this); }

bool LynelCloseBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cad0u, 0x1048caccu, 0x10121bb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x10121ba0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10121b90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10121b80u>>(type);
}

bool LynelCloseBattle::isFailed() const {
    constexpr s32 kGuardBack = 1;
    if (mFlags.isOn(Flag_Failed))
        return true;
    if (vcallSelf<u32, 0x24u>(vcallSelf<ksys::act::ai::ActionBase*, 0xd4u>(this)) != 0u)
        return true;
    if (*mBackAngleAction_s != kGuardBack)
        return false;
    botw::GuestLocal<sead::SafeString> attack(sead::SafeString::fromGuestAddr(0x10121c20u));
    return botw::abi::call<u32>(kAiIsCurrentChild, this, attack.ptr()) != 0u &&
           vcallSelf<u32, 0x2cu>(vcallSelf<ksys::act::ai::ActionBase*, 0xd4u>(this)) != 0u &&
           botw::abi::call<u32>(0x027404dcu, this) != 0u;
}

BOTW_EXPORT(0x02740adc, &LynelCloseBattle::loadParams_);

BOTW_EXPORT(0x02740444, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02740498, &LynelCloseBattle::init_);
BOTW_EXPORT(0x02740ad8, &LynelCloseBattle::leave_);
BOTW_EXPORT(0x02740dbc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02740e80, &LynelCloseBattle::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x027403d0, (&constructAiZero<LynelCloseBattle, 0x02596418u, 0x10121c38u, 0xcu>));
BOTW_EXPORT(0x02740c40, &LynelCloseBattle::isFailed);

} // namespace uking::ai

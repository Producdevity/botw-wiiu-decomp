// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelCloseBattle.h"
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

BOTW_EXPORT(0x02740adc, &LynelCloseBattle::loadParams_);

BOTW_EXPORT(0x02740444, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02740498, &LynelCloseBattle::init_);
BOTW_EXPORT(0x02740ad8, &LynelCloseBattle::leave_);
BOTW_EXPORT(0x02740dbc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02740e80, &LynelCloseBattle::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x027403d0, (&constructAiZero<LynelCloseBattle, 0x02596418u, 0x10121c38u, 0xcu>));

} // namespace uking::ai

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelChaseBattleMove.h"

namespace uking::ai {

void LynelChaseBattleMove::loadParams_() {
    getStaticParam(&mSlowDownDist_s, "SlowDownDist");
    getStaticParam(&mSpeedUpDist_s, "SpeedUpDist");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getStaticParam(&mCloseStartDist_s, "CloseStartDist");
}

bool LynelChaseBattleMove::init_(sead::Heap* heap) { return true; }

void LynelChaseBattleMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mField3c = 20.0f;
    mField40 = -1.0f;
    mField38 = 20.0f;
    const f32 result = botw::abi::call<f32>(0x0273f1d0u, this);
    if (botw::abi::call<bool>(0x0273f280u, this, result))
        botw::abi::call<void>(0x0273f2a4u, this);
    else
        botw::abi::call<void>(0x0273f354u, this);
}

void LynelChaseBattleMove::leave_() {}

bool LynelChaseBattleMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cac8u, 0x1048cac4u, 0x10121990u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10121980u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10121970u>>(type);
}

BOTW_EXPORT(0x0273fe98, &LynelChaseBattleMove::loadParams_);

BOTW_EXPORT(0x0273f174, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0273f1c8, &LynelChaseBattleMove::init_);
BOTW_EXPORT(0x0273f404, &LynelChaseBattleMove::enter_);
BOTW_EXPORT(0x0273fe94, &LynelChaseBattleMove::leave_);
BOTW_EXPORT(0x02740314, &LynelChaseBattleMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai

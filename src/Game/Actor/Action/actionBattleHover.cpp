// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBattleHover.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool BattleHover::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487938u, 0x10487934u, 0x10023d30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487930u, 0x1048792cu, 0x10023d20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487928u, 0x10487924u, 0x10023d10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487920u, 0x1048791cu, 0x10023d00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10023cf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10023ce0u>>(type);
}

bool BattleHover::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0229fcdcu, this, heap);
}
void BattleHover::leave_() { botw::abi::tail_call<void>(0x0229fe7cu, this); }

void BattleHover::loadParams_() {
    botw::abi::call<void>(0x0229fe80u, this);
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void BattleHover::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0229fce0u, this);
    botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x4c), detail::ptrOf(mActor));
}

BOTW_EXPORT(0x0210e944, &BattleHover::enter_);
BOTW_EXPORT(0x0210eaa4, &BattleHover::loadParams_);
BOTW_EXPORT(0x0210e940, &BattleHover::init_);
BOTW_EXPORT(0x0210eaa0, &BattleHover::leave_);
BOTW_EXPORT(0x0210eee4, &BattleHover::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

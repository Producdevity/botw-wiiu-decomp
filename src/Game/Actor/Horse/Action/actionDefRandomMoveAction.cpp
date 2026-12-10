// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionDefRandomMoveAction.h"

namespace uking::action {

void DefRandomMoveAction::loadParams_() {
    botw::abi::call<void>(0x03116c8cu, this); // uking::action::RandomMoveAction::loadParams_
    getStaticParam(&mRadiusLimit_s, "RadiusLimit");
    getStaticParam(&mMaxMoveSpeed_s, "MaxMoveSpeed");
    getStaticParam(&mMinMoveSpeed_s, "MinMoveSpeed");
    getStaticParam(&mMaxMoveDistance_s, "MaxMoveDistance");
    getStaticParam(&mMinMoveDistance_s, "MinMoveDistance");
    getStaticParam(&mMaxMoveAngle_s, "MaxMoveAngle");
    getStaticParam(&mIsUseBasepos_s, "IsUseBasepos");
    getDynamicParam(&mBasePos_d, "BasePos");
}

bool DefRandomMoveAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fcf0u, 0x10492cccu, 0x102a7000u>,
        sead::RuntimeTypeInfo::TypeNode<0x104881d4u, 0x104881d0u, 0x102a6ff0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a6fe0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a6fd0u>>(type);
}

void DefRandomMoveAction::leave_() { botw::abi::tail_call<void>(0x03116c10u, this); }

BOTW_EXPORT(0x032c00e0, &DefRandomMoveAction::leave_);
BOTW_EXPORT(0x032c00e4, &DefRandomMoveAction::loadParams_);

BOTW_EXPORT(0x032c041c, &DefRandomMoveAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032c06a8, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action

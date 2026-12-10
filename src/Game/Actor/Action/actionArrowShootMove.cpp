// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionArrowShootMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ArrowShootMove::loadParams_() {
    getDynamicParam(&mIsShootByPlayer_d, "IsShootByPlayer");
    getDynamicParam(&mFirstSpeed_d, "FirstSpeed");
    getDynamicParam(&mAccel_d, "Accel");
    getDynamicParam(&mAimSpeed_d, "AimSpeed");
    getDynamicParam(&mFallAccel_d, "FallAccel");
    getDynamicParam(&mFallAimSpeed_d, "FallAimSpeed");
    getDynamicParam(&mGravity_d, "Gravity");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mAtPoint_d, "AtPoint");
    getDynamicParam(&mAtRange_d, "AtRange");
    getDynamicParam(&mAtImpulse_d, "AtImpulse");
    getDynamicParam(&mAtImpact_d, "AtImpact");
    getDynamicParam(&mRelativeVel_d, "RelativeVel");
    getDynamicParam(&mAtAttr_d, "AtAttr");
    getStaticParam(&mFallSpeedRatioByRange_s, "FallSpeedRatioByRange");
    getDynamicParam(&mAtMinDamage_d, "AtMinDamage");
}

bool ArrowShootMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104876a4u, 0x104876a0u, 0x1001cb40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001cb30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001cb20u>>(type);
}

void ArrowShootMove::leave_() {
    u8 val_1 = detail::readField<u8>(this, 0xf1);
    if (val_1 != 0) {
        botw::abi::call<void>(0x020e50bcu, this);
        return;
    }
    botw::abi::call<void>(0x020e4fa0u, this);
    botw::abi::call<void>(0x020e50bcu, this);
}

BOTW_EXPORT(0x020e5140, &ArrowShootMove::leave_);
BOTW_EXPORT(0x020e29ac, &ArrowShootMove::loadParams_);

BOTW_EXPORT(0x020e81f8, &ArrowShootMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020e82b4, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action

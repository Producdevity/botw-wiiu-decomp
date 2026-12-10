// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLinearFlyAttackBase.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void LinearFlyAttackBase::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mAttackSpeed_s, "AttackSpeed");
    getStaticParam(&mAttackSlowDownRatio_s, "AttackSlowDownRatio");
    getStaticParam(&mTargetHeightOffset_s, "TargetHeightOffset");
    getStaticParam(&mThroughDist_s, "ThroughDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LinearFlyAttackBase::init_(sead::Heap* heap) { return true; }

bool LinearFlyAttackBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489984u, 0x10489988u, 0x10079ee0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10079ea8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10079e98u>>(type);
}

void LinearFlyAttackBase::leave_() {
    botw::abi::call<void>(0x022e6948u, this);
    botw::abi::call<void>(0x022e69a0u, this);
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x3a0);
        if (val_2 == 0) {
            botw::abi::call<void>(0x0294f828u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x28));
            return;
        }
        botw::abi::call<void>(0x034c0f1cu, val_2);
        botw::abi::call<void>(0x0294f828u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x28));
        return;
    } else {
        botw::abi::call<void>(0x0344bafcu, res_1);
        u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x3a0);
        if (val_3 == 0) {
            botw::abi::call<void>(0x0294f828u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x28));
            return;
        }
        botw::abi::call<void>(0x034c0f1cu, val_3);
        botw::abi::call<void>(0x0294f828u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x28));
        return;
    }
}

BOTW_EXPORT(0x022e69e0, &LinearFlyAttackBase::leave_);
BOTW_EXPORT(0x022e6a50, &LinearFlyAttackBase::loadParams_);

BOTW_EXPORT(0x022e620c, &LinearFlyAttackBase::init_);
BOTW_EXPORT(0x022e7074, &LinearFlyAttackBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

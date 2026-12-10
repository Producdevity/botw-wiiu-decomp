// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPlayerSlippingDown.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool PlayerSlippingDown::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490028u, 0x10493260u, 0x102b46acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102b469cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102b468cu>>(type);
}

bool PlayerSlippingDown::init_(sead::Heap* heap) { return true; }

void PlayerSlippingDown::loadParams_() {
    getStaticParam(&mDamageInterval_s, "DamageInterval");
    getStaticParam(&mDamageVal_s, "DamageVal");
    getStaticParam(&mChangeableInterval_s, "ChangeableInterval");
    getStaticParam(&mChangeableIntervalInAir_s, "ChangeableIntervalInAir");
    getStaticParam(&mEnableSpeedDamage_s, "EnableSpeedDamage");
    getDynamicParam(&mInitAddLinearImpulse_d, "InitAddLinearImpulse");
    getDynamicParam(&mInitAddRollImpulse_d, "InitAddRollImpulse");
    getDynamicParam(&mIsAddImpulse_d, "IsAddImpulse");
}

bool PlayerSlippingDown::isChangeable() const {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x3a0);
    u32 res_2 = botw::abi::call<u32>(0x034c1614u, val_1);
    if (res_2 == 0) {
        f32 fval_3 = detail::readField<f32>(this, 0x40);
        f32 fval_4 = detail::readField<f32>(detail::ptrOf(mChangeableIntervalInAir_s), 0x0);
        if (!(fval_3 < fval_4)) {
            return ((1u & 0xffu)) != 0;
        }
        return ((0u & 0xffu)) != 0;
    } else {
        f32 fval_5 = detail::readField<f32>(this, 0x3c);
        f32 fval_6 = detail::readField<f32>(detail::ptrOf(mChangeableInterval_s), 0x0);
        if (fval_5 < fval_6) {
            return ((0u & 0xffu)) != 0;
        } else {
            return ((1u & 0xffu)) != 0;
        }
    }
}

BOTW_EXPORT(0x03348c48, &PlayerSlippingDown::isChangeable);
BOTW_EXPORT(0x0334a328, &PlayerSlippingDown::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x03348bf4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x03348cbc, &PlayerSlippingDown::init_);
BOTW_EXPORT(0x03349a90, &PlayerSlippingDown::loadParams_);

} // namespace uking::action

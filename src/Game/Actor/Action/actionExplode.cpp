// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionExplode.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void Explode::loadParams_() {
    getStaticParam(&mSizeUpTime_s, "SizeUpTime");
    getStaticParam(&mExplodeTime_s, "ExplodeTime");
    getStaticParam(&mAttackIntensity_s, "AttackIntensity");
    getStaticParam(&mUseDefaultEffect_s, "UseDefaultEffect");
    getStaticParam(&mIsDelete_s, "IsDelete");
    getStaticParam(&mIsDamageGuarantee_s, "IsDamageGuarantee");
    getStaticParam(&mIsVanish_s, "IsVanish");
}

bool Explode::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104880c0u, 0x104880c4u, 0x10045450u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10045440u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10045430u>>(type);
}

void Explode::leave_() {
    u32 val_1 = detail::readField<u32>(this, 0x2c);
    if (val_1 == 0) {
        u8 val_2 = detail::readField<u8>(detail::ptrOf(mIsDelete_s), 0x0);
        if (val_2 != 0) {
            return;
        }
        u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x3a0);
        if (val_3 == 0) {
            return;
        }
        botw::abi::call<void>(0x034c0f1cu, val_3);
        botw::abi::call<void>(0x034c1460u, val_3);
        return;
    } else {
        botw::abi::call<void>(0x02c19bfcu, val_1);
        u8 val_4 = detail::readField<u8>(detail::ptrOf(mIsDelete_s), 0x0);
        if (val_4 != 0) {
            return;
        }
        u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0x3a0);
        if (val_5 == 0) {
            return;
        }
        botw::abi::call<void>(0x034c0f1cu, val_5);
        botw::abi::call<void>(0x034c1460u, val_5);
        return;
    }
}

BOTW_EXPORT(0x021cce40, &Explode::leave_);
BOTW_EXPORT(0x021ccea8, &Explode::loadParams_);

BOTW_EXPORT(0x021cd4e0, &Explode::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

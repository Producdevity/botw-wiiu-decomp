// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSandwormBlownOff.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SandwormBlownOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a3bcu, 0x1048a3c0u, 0x10097654u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10097644u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10097634u>>(type);
}

bool SandwormBlownOff::init_(sead::Heap* heap) { return true; }

void SandwormBlownOff::loadParams_() {
    getStaticParam(&mLimitDamage_s, "LimitDamage");
    getStaticParam(&mSandOffsetSpeed_s, "SandOffsetSpeed");
    getStaticParam(&mTargetSandOffset_s, "TargetSandOffset");
    getStaticParam(&mTimer_s, "Timer");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mDamageASName_s, "DamageASName");
    getStaticParam(&mSmallDamageASName_s, "SmallDamageASName");
    getStaticParam(&mDamageRigidName_s, "DamageRigidName");
}

void SandwormBlownOff::leave_() {
    detail::writeField<u16>(this, 0x62, static_cast<u16>(0xffffffffu));
    detail::writeField<u16>(this, 0x40, static_cast<u16>(0xffffffffu));
    detail::writeField<u16>(this, 0x42, static_cast<u16>(0xffffffffu));
    detail::writeField<u16>(this, 0x60, static_cast<u16>(0xffffffffu));
    auto* gval_1 = detail::readGlobalPtr(0x10488d50u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x1048a3b0u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        detail::writeField<f32>(detail::ptrOf(mActor), 0xf34, 0.0f);
        return;
    } else {
        detail::writeGlobal<u32>(0x10488d50u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x1048a3b0u, static_cast<u32>(0x100976a4u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x1048a3b0u));
        if (res_3 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        detail::writeField<f32>(detail::ptrOf(mActor), 0xf34, 0.0f);
        return;
    }
}

BOTW_EXPORT(0x023938c4, &SandwormBlownOff::leave_);
BOTW_EXPORT(0x02393d80, &SandwormBlownOff::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02392eac, &SandwormBlownOff::init_);
BOTW_EXPORT(0x02393964, &SandwormBlownOff::loadParams_);

} // namespace uking::action

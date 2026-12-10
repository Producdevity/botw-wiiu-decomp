// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossShieldBashAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void SiteBossShieldBashAttack::loadParams_() {
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mInitSpeed_s, "InitSpeed");
    getStaticParam(&mKeepDist_s, "KeepDist");
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool SiteBossShieldBashAttack::init_(sead::Heap* heap) { return true; }

bool SiteBossShieldBashAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a770u, 0x1048a76cu, 0x100a31acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a319cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a318cu>>(type);
}

void SiteBossShieldBashAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x34), detail::ptrOf(mActor));
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100a3278u), 0u, 0u, 0u, -1.0f);
    detail::writeField<u8>(this, 0x59, static_cast<u8>(0u));
    detail::writeField<u8>(this, 0x58, static_cast<u8>(1u));
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mInitSpeed_s), 0x0);
    detail::writeField<f32>(this, 0x28, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::ptrOf(mInitSpeed_s), 0x0);
    detail::writeField<f32>(this, 0x2c, fval_3);
    detail::vcallAt<void>(this, 0xc, 0x10c);
    auto* gval_4 = detail::readGlobalPtr(0x10487aa4u);
    if (gval_4 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_5 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10487aa0u));
        if (res_5 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 val_6 = detail::readField<u32>(detail::ptrOf(mActor), 0xf00);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xf00, static_cast<u32>((val_6 | 4u)));
        return;
    } else {
        detail::writeGlobal<u32>(0x10487aa4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10487aa0u, static_cast<u32>(0x100a31fcu));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_7 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10487aa0u));
        if (res_7 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 val_8 = detail::readField<u32>(detail::ptrOf(mActor), 0xf00);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xf00, static_cast<u32>((val_8 | 4u)));
        return;
    }
}

void SiteBossShieldBashAttack::leave_() {
    detail::vcallAt<void>(this, 0xc, 0x11c);
    detail::vcallAt<void>(this, 0xc, 0x104);
}

bool SiteBossShieldBashAttack::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x58);
    return (val_1) != 0;
}

BOTW_EXPORT(0x023d1210, &SiteBossShieldBashAttack::enter_);
BOTW_EXPORT(0x023d19d0, &SiteBossShieldBashAttack::leave_);
BOTW_EXPORT(0x023d25f8, &SiteBossShieldBashAttack::isChangeable);
BOTW_EXPORT(0x023d1a1c, &SiteBossShieldBashAttack::loadParams_);

BOTW_EXPORT(0x023d11b4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023d1208, &SiteBossShieldBashAttack::init_);
BOTW_EXPORT(0x023d253c, &SiteBossShieldBashAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStalEnemyHideWait.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool StalEnemyHideWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a920u, 0x1048a924u, 0x100a88c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100a88b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a88a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a8898u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a8888u>>(type);
}

void StalEnemyHideWait::calc_() { botw::abi::tail_call<void>(0x023fe96cu, this); }

void StalEnemyHideWait::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this);
    getStaticParam(&mASName_s, "ASName");
}

void StalEnemyHideWait::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023fe95cu, this);
    botw::abi::call<void>(0x023f49bcu, this, 1u);
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_1 = detail::readField<u32>(this, 0x18);
    botw::abi::call<void>(0x037946f0u, this, val_1, 1u, 0u, 0u, -1.0f);
    auto* gval_2 = detail::readGlobalPtr(0x10485ce0u);
    if (gval_2 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            mFlags.set(Flag_Changeable);
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10485ce4u));
        if (res_4 == 0) {
            mFlags.set(Flag_Changeable);
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            mFlags.set(Flag_Changeable);
            return;
        }
        u8 val_7 = detail::readField<u8>(detail::ptrOf(mActor), 0x708);
        detail::writeField<u8>(detail::ptrOf(mActor), 0x708,
                               static_cast<u8>((val_7 & 0xfffffffeu)));
        mFlags.set(Flag_Changeable);
        return;
    } else {
        detail::writeGlobal<u32>(0x10485ce0u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10485ce4u, static_cast<u32>(0x100a88e8u));
        if (detail::ptrOf(mActor) == nullptr) {
            mFlags.set(Flag_Changeable);
            return;
        }
        u32 res_10 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10485ce4u));
        if (res_10 == 0) {
            mFlags.set(Flag_Changeable);
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            mFlags.set(Flag_Changeable);
            return;
        }
        u8 val_13 = detail::readField<u8>(detail::ptrOf(mActor), 0x708);
        detail::writeField<u8>(detail::ptrOf(mActor), 0x708,
                               static_cast<u8>((val_13 & 0xfffffffeu)));
        mFlags.set(Flag_Changeable);
        return;
    }
}

void StalEnemyHideWait::leave_() {
    botw::abi::call<void>(0x023fec98u, this);
    botw::abi::call<void>(0x023f49bcu, this, 0u);
    auto* gval_1 = detail::readGlobalPtr(0x10485ce0u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10485ce4u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u8 val_3 = detail::readField<u8>(detail::ptrOf(mActor), 0x708);
        detail::writeField<u8>(detail::ptrOf(mActor), 0x708, static_cast<u8>((val_3 | 1u)));
        return;
    } else {
        detail::writeGlobal<u32>(0x10485ce0u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10485ce4u, static_cast<u32>(0x100a88e8u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10485ce4u));
        if (res_4 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u8 val_5 = detail::readField<u8>(detail::ptrOf(mActor), 0x708);
        detail::writeField<u8>(detail::ptrOf(mActor), 0x708, static_cast<u8>((val_5 | 1u)));
        return;
    }
}

BOTW_EXPORT(0x023f4aac, &StalEnemyHideWait::enter_);
BOTW_EXPORT(0x023f4b98, &StalEnemyHideWait::leave_);
BOTW_EXPORT(0x023f4c38, &StalEnemyHideWait::loadParams_);
BOTW_EXPORT(0x023f4b94, &StalEnemyHideWait::calc_);
BOTW_EXPORT(0x023f4960, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023f4d6c, &StalEnemyHideWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStalEnemyHeadShotReaction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool StalEnemyHeadShotReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a91cu, 0x1048a918u, 0x100a86e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100a86d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a86c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a86b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a86a8u>>(type);
}

bool StalEnemyHeadShotReaction::init_(sead::Heap* heap) { return true; }

void StalEnemyHeadShotReaction::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this); // base::loadParams_
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mUseAddVec_s, "UseAddVec");
    getStaticParam(&mIsTgOff_s, "IsTgOff");
    getStaticParam(&mIsDropWeapon_s, "IsDropWeapon");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mHeadBoneKey_s, "HeadBoneKey");
    getStaticParam(&mAddVec_s, "AddVec");
    getStaticParam(&mRotVec_s, "RotVec");
}

void StalEnemyHeadShotReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023fe95cu, this);
    detail::writeField<u32>(this, 0x48, static_cast<u32>(0u));
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsTgOff_s), 0x0);
    if (val_1 == 0) {
        void* ptr_2 = detail::readPtr(this, 0x30);
        const u8 gval_3 = detail::readGlobal<u8>(0x10263a00u);
        u8 val_4 = detail::readField<u8>(ptr_2, 0x0);
        if (static_cast<u32>(val_4) == static_cast<u32>(gval_3)) {
            botw::abi::call<void>(0x023f3c80u, this);
            u8 val_5 = detail::readField<u8>(detail::ptrOf(mIsDropWeapon_s), 0x0);
            if (val_5 == 0) {
                u8 val_6 = detail::readField<u8>(detail::ptrOf(mIsChangeable_s), 0x0);
                if (val_6 == 0) {
                    return;
                }
                mFlags.set(Flag_Changeable);
                return;
            } else {
                botw::abi::call<void>(0x0294dac4u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x10549dd0u), 0u, 0u, 0u, 0u);
                u8 val_8 = detail::readField<u8>(detail::ptrOf(mIsChangeable_s), 0x0);
                if (val_8 == 0) {
                    return;
                }
                mFlags.set(Flag_Changeable);
                return;
            }
        } else {
            detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
            u32 val_10 = detail::readField<u32>(this, 0x30);
            botw::abi::call<void>(0x037946f0u, this, val_10, 0u, 0u, 0u, -1.0f);
            botw::abi::call<void>(0x023f3c80u, this);
            u8 val_11 = detail::readField<u8>(detail::ptrOf(mIsDropWeapon_s), 0x0);
            if (val_11 == 0) {
                u8 val_12 = detail::readField<u8>(detail::ptrOf(mIsChangeable_s), 0x0);
                if (val_12 == 0) {
                    return;
                }
                mFlags.set(Flag_Changeable);
                return;
            } else {
                botw::abi::call<void>(0x0294dac4u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x10549dd0u), 0u, 0u, 0u, 0u);
                u8 val_14 = detail::readField<u8>(detail::ptrOf(mIsChangeable_s), 0x0);
                if (val_14 == 0) {
                    return;
                }
                mFlags.set(Flag_Changeable);
                return;
            }
        }
    } else {
        botw::abi::call<void>(0x02c1a924u, detail::ptrOf(mActor));
        void* ptr_16 = detail::readPtr(this, 0x30);
        const u8 gval_17 = detail::readGlobal<u8>(0x10263a00u);
        u8 val_18 = detail::readField<u8>(ptr_16, 0x0);
        if (static_cast<u32>(val_18) == static_cast<u32>(gval_17)) {
            botw::abi::call<void>(0x023f3c80u, this);
            u8 val_19 = detail::readField<u8>(detail::ptrOf(mIsDropWeapon_s), 0x0);
            if (val_19 == 0) {
                u8 val_20 = detail::readField<u8>(detail::ptrOf(mIsChangeable_s), 0x0);
                if (val_20 == 0) {
                    return;
                }
                mFlags.set(Flag_Changeable);
                return;
            } else {
                botw::abi::call<void>(0x0294dac4u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x10549dd0u), 0u, 0u, 0u, 0u);
                u8 val_22 = detail::readField<u8>(detail::ptrOf(mIsChangeable_s), 0x0);
                if (val_22 == 0) {
                    return;
                }
                mFlags.set(Flag_Changeable);
                return;
            }
        } else {
            detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
            u32 val_24 = detail::readField<u32>(this, 0x30);
            botw::abi::call<void>(0x037946f0u, this, val_24, 0u, 0u, 0u, -1.0f);
            botw::abi::call<void>(0x023f3c80u, this);
            u8 val_25 = detail::readField<u8>(detail::ptrOf(mIsDropWeapon_s), 0x0);
            if (val_25 == 0) {
                u8 val_26 = detail::readField<u8>(detail::ptrOf(mIsChangeable_s), 0x0);
                if (val_26 == 0) {
                    return;
                }
                mFlags.set(Flag_Changeable);
                return;
            } else {
                botw::abi::call<void>(0x0294dac4u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x10549dd0u), 0u, 0u, 0u, 0u);
                u8 val_28 = detail::readField<u8>(detail::ptrOf(mIsChangeable_s), 0x0);
                if (val_28 == 0) {
                    return;
                }
                mFlags.set(Flag_Changeable);
                return;
            }
        }
    }
}

BOTW_EXPORT(0x023f4304, &StalEnemyHeadShotReaction::enter_);
BOTW_EXPORT(0x023f478c, &StalEnemyHeadShotReaction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023f3c24, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023f3c78, &StalEnemyHeadShotReaction::init_);
BOTW_EXPORT(0x023f44fc, &StalEnemyHeadShotReaction::loadParams_);

} // namespace uking::action

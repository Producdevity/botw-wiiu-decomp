// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRagdoll.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void Ragdoll::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mInWaterDownTime_s, "InWaterDownTime");
    getStaticParam(&mForceFinishTime_s, "ForceFinishTime");
    getStaticParam(&mOnGroundDownTime_s, "OnGroundDownTime");
    getStaticParam(&mStartUpdateFriction_s, "StartUpdateFriction");
    getStaticParam(&mWeaponDropSpeedXZ_s, "WeaponDropSpeedXZ");
    getStaticParam(&mWeaponDropSpeedY_s, "WeaponDropSpeedY");
    getStaticParam(&mGetUpGroundAngle_s, "GetUpGroundAngle");
    getStaticParam(&mForceEndWaterDepth_s, "ForceEndWaterDepth");
    getStaticParam(&mIsWaitAS_s, "IsWaitAS");
    getStaticParam(&mIsItemDrop_s, "IsItemDrop");
    getStaticParam(&mIsCheckVibrate_s, "IsCheckVibrate");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mPosBaseRagdollRbName_s, "PosBaseRagdollRbName");
    getStaticParam(&mStableASName_s, "StableASName");
    getStaticParam(&mDownBackCtrlOffset_s, "DownBackCtrlOffset");
    getStaticParam(&mDownFrontCtrlOffset_s, "DownFrontCtrlOffset");
    getAITreeVariable(&mCRBOffsetUnit_a, "CRBOffsetUnit");
}

bool Ragdoll::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487104u, 0x10487108u, 0x10090f60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10090f40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10090f30u>>(type);
}

void Ragdoll::leave_() {
    botw::abi::call<void>(0x0236bedcu, this);
    auto* gval_1 = detail::readGlobalPtr(0x10485ce0u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            detail::vcallAt<void>(this, 0xc, 0x13c, detail::globalPtr(0x10485ce4u));
            u32 res_2 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
            if (res_2 == 0) {
                return;
            }
            botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x9c), res_2);
            botw::abi::call<void>(0x02b6181cu, detail::fieldPtr(this, 0x9c), res_2);
            botw::abi::call<void>(0x0344bafcu, res_2);
            return;
        } else {
            u32 res_3 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x10485ce4u));
            if (res_3 != 0) {
                if (detail::ptrOf(mActor) == nullptr) {
                    detail::vcallAt<void>(this, 0xc, 0x13c);
                    u32 res_4 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
                    if (res_4 == 0) {
                        return;
                    }
                    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x9c), res_4);
                    botw::abi::call<void>(0x02b6181cu, detail::fieldPtr(this, 0x9c), res_4);
                    botw::abi::call<void>(0x0344bafcu, res_4);
                    return;
                } else {
                    u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0x550);
                    if (val_5 == 0) {
                        detail::vcallAt<void>(this, 0xc, 0x13c);
                        u32 res_6 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
                        if (res_6 == 0) {
                            return;
                        }
                        botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x9c), res_6);
                        botw::abi::call<void>(0x02b6181cu, detail::fieldPtr(this, 0x9c), res_6);
                        botw::abi::call<void>(0x0344bafcu, res_6);
                        return;
                    } else {
                        botw::abi::call<void>(0x02b0cf54u, val_5);
                        detail::vcallAt<void>(this, 0xc, 0x13c);
                        u32 res_7 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
                        if (res_7 == 0) {
                            return;
                        }
                        botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x9c), res_7);
                        botw::abi::call<void>(0x02b6181cu, detail::fieldPtr(this, 0x9c), res_7);
                        botw::abi::call<void>(0x0344bafcu, res_7);
                        return;
                    }
                }
            } else {
                detail::vcallAt<void>(this, 0xc, 0x13c);
                u32 res_8 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
                if (res_8 == 0) {
                    return;
                }
                botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x9c), res_8);
                botw::abi::call<void>(0x02b6181cu, detail::fieldPtr(this, 0x9c), res_8);
                botw::abi::call<void>(0x0344bafcu, res_8);
                return;
            }
        }
    } else {
        detail::writeGlobal<u32>(0x10485ce0u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10485ce4u, static_cast<u32>(0x10090f70u));
        if (detail::ptrOf(mActor) == nullptr) {
            detail::vcallAt<void>(this, 0xc, 0x13c, detail::globalPtr(0x10485ce4u));
            u32 res_9 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
            if (res_9 == 0) {
                return;
            }
            botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x9c), res_9);
            botw::abi::call<void>(0x02b6181cu, detail::fieldPtr(this, 0x9c), res_9);
            botw::abi::call<void>(0x0344bafcu, res_9);
            return;
        } else {
            u32 res_10 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                              detail::globalPtr(0x10485ce4u));
            if (res_10 != 0) {
                if (detail::ptrOf(mActor) == nullptr) {
                    detail::vcallAt<void>(this, 0xc, 0x13c);
                    u32 res_11 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
                    if (res_11 == 0) {
                        return;
                    }
                    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x9c), res_11);
                    botw::abi::call<void>(0x02b6181cu, detail::fieldPtr(this, 0x9c), res_11);
                    botw::abi::call<void>(0x0344bafcu, res_11);
                    return;
                } else {
                    u32 val_12 = detail::readField<u32>(detail::ptrOf(mActor), 0x550);
                    if (val_12 == 0) {
                        detail::vcallAt<void>(this, 0xc, 0x13c);
                        u32 res_13 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
                        if (res_13 == 0) {
                            return;
                        }
                        botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x9c), res_13);
                        botw::abi::call<void>(0x02b6181cu, detail::fieldPtr(this, 0x9c), res_13);
                        botw::abi::call<void>(0x0344bafcu, res_13);
                        return;
                    } else {
                        botw::abi::call<void>(0x02b0cf54u, val_12);
                        detail::vcallAt<void>(this, 0xc, 0x13c);
                        u32 res_14 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
                        if (res_14 == 0) {
                            return;
                        }
                        botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x9c), res_14);
                        botw::abi::call<void>(0x02b6181cu, detail::fieldPtr(this, 0x9c), res_14);
                        botw::abi::call<void>(0x0344bafcu, res_14);
                        return;
                    }
                }
            } else {
                detail::vcallAt<void>(this, 0xc, 0x13c);
                u32 res_15 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
                if (res_15 == 0) {
                    return;
                }
                botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x9c), res_15);
                botw::abi::call<void>(0x02b6181cu, detail::fieldPtr(this, 0x9c), res_15);
                botw::abi::call<void>(0x0344bafcu, res_15);
                return;
            }
        }
    }
}

BOTW_EXPORT(0x0236bf90, &Ragdoll::leave_);
BOTW_EXPORT(0x0236c0a4, &Ragdoll::loadParams_);

BOTW_EXPORT(0x0236d088, &Ragdoll::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

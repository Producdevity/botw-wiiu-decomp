// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSpearAttackBase.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void SiteBossSpearAttackBase::loadParams_() {
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAddAttackPower_s, "AddAttackPower");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mBaseRotRatio_s, "BaseRotRatio");
    getStaticParam(&mJustAvoidAngle_s, "JustAvoidAngle");
    getStaticParam(&mJustAvoidSideDist_s, "JustAvoidSideDist");
    getStaticParam(&mJustAvoidBackDist_s, "JustAvoidBackDist");
    getStaticParam(&mTargetOffsetLowAtRotate_s, "TargetOffsetLowAtRotate");
    getStaticParam(&mTargetOffsetHighAtRotate_s, "TargetOffsetHighAtRotate");
    getStaticParam(&mCanBreakIceBlock_s, "CanBreakIceBlock");
    getStaticParam(&mIsOnSpine1Rotate_s, "IsOnSpine1Rotate");
    getStaticParam(&mIsOnSpine2Rotate_s, "IsOnSpine2Rotate");
    getStaticParam(&mIsOnSpine3Rotate_s, "IsOnSpine3Rotate");
    getStaticParam(&mCanJustAvoid_s, "CanJustAvoid");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool SiteBossSpearAttackBase::init_(sead::Heap* heap) { return true; }

bool SiteBossSpearAttackBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a794u, 0x1048a790u, 0x100a3b30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a3b20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a3b10u>>(type);
}

void SiteBossSpearAttackBase::leave_() {
    botw::abi::call<void>(0x023d6ef0u, this);
    auto* gval_1 = detail::readGlobalPtr(0x10487aa4u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10487aa0u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u8 val_3 = detail::readField<u8>(detail::ptrOf(mActor), 0x1904);
        if (val_3 == 0) {
            u8 val_4 = detail::readField<u8>(detail::ptrOf(mActor), 0x1905);
            if (val_4 == 0) {
                return;
            }
            f32 fval_5 = detail::readField<f32>(detail::ptrOf(mActor), 0x190c);
            f32 fval_6 = detail::readField<f32>(detail::ptrOf(mActor), 0x1914);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1908, fval_5);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1910, fval_6);
            detail::writeField<u8>(detail::ptrOf(mActor), 0x1905, static_cast<u8>(0u));
            return;
        } else {
            u8 val_7 = detail::readField<u8>(detail::ptrOf(mActor), 0x1907);
            detail::writeField<u8>(detail::ptrOf(mActor), 0x1904, static_cast<u8>(0u));
            detail::writeField<u8>(detail::ptrOf(mActor), 0x1906, static_cast<u8>(val_7));
            u8 val_8 = detail::readField<u8>(detail::ptrOf(mActor), 0x1905);
            if (val_8 == 0) {
                return;
            }
            f32 fval_9 = detail::readField<f32>(detail::ptrOf(mActor), 0x190c);
            f32 fval_10 = detail::readField<f32>(detail::ptrOf(mActor), 0x1914);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1908, fval_9);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1910, fval_10);
            detail::writeField<u8>(detail::ptrOf(mActor), 0x1905, static_cast<u8>(0u));
            return;
        }
    } else {
        detail::writeGlobal<u32>(0x10487aa4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10487aa0u, static_cast<u32>(0x100a3b80u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_11 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10487aa0u));
        if (res_11 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u8 val_12 = detail::readField<u8>(detail::ptrOf(mActor), 0x1904);
        if (val_12 == 0) {
            u8 val_13 = detail::readField<u8>(detail::ptrOf(mActor), 0x1905);
            if (val_13 == 0) {
                return;
            }
            f32 fval_14 = detail::readField<f32>(detail::ptrOf(mActor), 0x190c);
            f32 fval_15 = detail::readField<f32>(detail::ptrOf(mActor), 0x1914);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1908, fval_14);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1910, fval_15);
            detail::writeField<u8>(detail::ptrOf(mActor), 0x1905, static_cast<u8>(0u));
            return;
        } else {
            u8 val_16 = detail::readField<u8>(detail::ptrOf(mActor), 0x1907);
            detail::writeField<u8>(detail::ptrOf(mActor), 0x1904, static_cast<u8>(0u));
            detail::writeField<u8>(detail::ptrOf(mActor), 0x1906, static_cast<u8>(val_16));
            u8 val_17 = detail::readField<u8>(detail::ptrOf(mActor), 0x1905);
            if (val_17 == 0) {
                return;
            }
            f32 fval_18 = detail::readField<f32>(detail::ptrOf(mActor), 0x190c);
            f32 fval_19 = detail::readField<f32>(detail::ptrOf(mActor), 0x1914);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1908, fval_18);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1910, fval_19);
            detail::writeField<u8>(detail::ptrOf(mActor), 0x1905, static_cast<u8>(0u));
            return;
        }
    }
}

bool SiteBossSpearAttackBase::isFinished() const {
    return botw::abi::tail_call<bool>(0x03794838u, this, 0u, 0u);
}

BOTW_EXPORT(0x023d7618, &SiteBossSpearAttackBase::leave_);
BOTW_EXPORT(0x023d80c0, &SiteBossSpearAttackBase::isFinished);
BOTW_EXPORT(0x023d76dc, &SiteBossSpearAttackBase::loadParams_);

BOTW_EXPORT(0x023d6b38, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023d6b8c, &SiteBossSpearAttackBase::init_);
BOTW_EXPORT(0x023d8004, &SiteBossSpearAttackBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

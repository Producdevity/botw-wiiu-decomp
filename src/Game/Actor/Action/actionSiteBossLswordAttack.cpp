// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossLswordAttack.h"

namespace uking::action {

void SiteBossLswordAttack::loadParams_() {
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
    getStaticParam(&mNearDist_s, "NearDist");
    getStaticParam(&mNearMoveSpeed_s, "NearMoveSpeed");
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mFarMoveSpeed_s, "FarMoveSpeed");
    getStaticParam(&mIsIgnoreCancelAttack_s, "IsIgnoreCancelAttack");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool SiteBossLswordAttack::isChangeable() const { return true; }

bool SiteBossLswordAttack::init_(sead::Heap* heap) { return true; }

bool SiteBossLswordAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a704u, 0x1048a708u, 0x100a1ae8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a1ad8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a1ac8u>>(type);
}

BOTW_EXPORT(0x023c730c, &SiteBossLswordAttack::loadParams_);

BOTW_EXPORT(0x023c67f4, &SiteBossLswordAttack::isChangeable);
BOTW_EXPORT(0x023c6a2c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023c6a80, &SiteBossLswordAttack::init_);
BOTW_EXPORT(0x023c84a4, &SiteBossLswordAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

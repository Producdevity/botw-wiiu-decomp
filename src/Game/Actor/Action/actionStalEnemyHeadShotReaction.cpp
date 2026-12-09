// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStalEnemyHeadShotReaction.h"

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

BOTW_EXPORT(0x023f478c, &StalEnemyHeadShotReaction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023f3c24, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023f3c78, &StalEnemyHeadShotReaction::init_);
BOTW_EXPORT(0x023f44fc, &StalEnemyHeadShotReaction::loadParams_);

} // namespace uking::action

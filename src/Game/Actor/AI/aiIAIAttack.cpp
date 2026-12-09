// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiIAIAttack.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void IAIAttack::loadParams_() {
    getStaticParam(&mOffsetLR_s, "OffsetLR");
    getStaticParam(&mCloseDistLR_s, "CloseDistLR");
    getStaticParam(&mClsoeDistFB_s, "ClsoeDistFB");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mIsAbleSkipNear_s, "IsAbleSkipNear");
    getStaticParam(&mTiredAngle_s, "TiredAngle");
}

bool IAIAttack::init_(sead::Heap* heap) { return true; }

void IAIAttack::leave_() {}

bool IAIAttack::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c690u, 0x1048c68cu, 0x10112704u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101126f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101126e4u>>(type);
}

bool IAIAttack::isChangeable() const { return false; }

BOTW_EXPORT(0x026ca37c, &IAIAttack::loadParams_);

BOTW_EXPORT(0x026c9e94, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026c9ee8, &IAIAttack::init_);
BOTW_EXPORT(0x026ca378, &IAIAttack::leave_);
BOTW_EXPORT(0x026caed0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026caf18, &IAIAttack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x026cafd4, &IAIAttack::isChangeable);

} // namespace uking::ai

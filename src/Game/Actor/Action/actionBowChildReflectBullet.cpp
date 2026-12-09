// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBowChildReflectBullet.h"

namespace uking::action {

bool BowChildReflectBullet::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487aa8u, 0x10487adcu, 0x10028258u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100281f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100281e8u>>(type);
}

bool BowChildReflectBullet::init_(sead::Heap* heap) { return true; }

void BowChildReflectBullet::leave_() {}

void BowChildReflectBullet::loadParams_() {
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getStaticParam(&mOffsetLength_s, "OffsetLength");
    getStaticParam(&mTargetOffsetY_s, "TargetOffsetY");
    getStaticParam(&mTargetMoveOffset_s, "TargetMoveOffset");
    getStaticParam(&mTargetMoveOffsetRandRange_s, "TargetMoveOffsetRandRange");
    getStaticParam(&mMoveRotateRate_s, "MoveRotateRate");
    getStaticParam(&mMoveRotateMax_s, "MoveRotateMax");
    getStaticParam(&mMoveRotateMin_s, "MoveRotateMin");
    getDynamicParam(&mID_d, "ID");
    getDynamicParam(&mXRotateAngle_d, "XRotateAngle");
    getDynamicParam(&mIsReflectAmongChild_d, "IsReflectAmongChild");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mMoveTargetPos_d, "MoveTargetPos");
    getDynamicParam(&mParentActor_d, "ParentActor");
}

BOTW_EXPORT(0x0212e378, &BowChildReflectBullet::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0212bcac, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0212bd00, &BowChildReflectBullet::init_);
BOTW_EXPORT(0x0212cf98, &BowChildReflectBullet::leave_);
BOTW_EXPORT(0x0212cf9c, &BowChildReflectBullet::loadParams_);

} // namespace uking::action

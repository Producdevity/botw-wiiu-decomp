// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionDefEscapeFreeMoveAction.h"

namespace uking::action {

bool DefEscapeFreeMoveAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fcecu, 0x10492cc8u, 0x102a6da0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a6d90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a6d80u>>(type);
}

bool DefEscapeFreeMoveAction::init_(sead::Heap* heap) { return true; }

void DefEscapeFreeMoveAction::loadParams_() {
    getStaticParam(&mRunAwaySpeed_s, "RunAwaySpeed");
    getStaticParam(&mRunAwayAngleSpeed_s, "RunAwayAngleSpeed");
    getStaticParam(&mRunAwayDistanceMax_s, "RunAwayDistanceMax");
    getStaticParam(&mRunAwayDistanceMin_s, "RunAwayDistanceMin");
    getStaticParam(&mRunAwayHeightOffset_s, "RunAwayHeightOffset");
    getStaticParam(&mAllowRandAngleVertical_s, "AllowRandAngleVertical");
    getStaticParam(&mAllowRandAngleHorizontal_s, "AllowRandAngleHorizontal");
    getStaticParam(&mInWater_s, "InWater");
    getStaticParam(&mIsSnake_s, "IsSnake");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x032bf298, &DefEscapeFreeMoveAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032bf354, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032bdbc4, &DefEscapeFreeMoveAction::init_);
BOTW_EXPORT(0x032bed40, &DefEscapeFreeMoveAction::loadParams_);

} // namespace uking::action

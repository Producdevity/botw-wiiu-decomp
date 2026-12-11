// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionShootArrow.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ShootArrow::isChangeable() const { return false; }

namespace {

struct ShootArrowActorView {
    BOTW_PAD(0x00, 0x39c);
    gptr<void> mAiParam{};
};
BOTW_CHECK_OFFSET(ShootArrowActorView, mAiParam, 0x39c);

} // namespace

void ShootArrow::loadParams_() {
    if (!reinterpret_cast<const ShootArrowActorView*>(detail::ptrOf(mActor))->mAiParam)
        return;
    getStaticParam(&mStopSpeedRatio_s, "StopSpeedRatio");
    getStaticParam(&mStopRotSpeedRatio_s, "StopRotSpeedRatio");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mOffsetRangeMin_s, "OffsetRangeMin");
    getStaticParam(&mOffsetRangeMax_s, "OffsetRangeMax");
    getStaticParam(&mOffsetRateByDist_s, "OffsetRateByDist");
    getStaticParam(&mOffsetRangeMinOutOfScreen_s, "OffsetRangeMinOutOfScreen");
    getStaticParam(&mOffsetRangeMaxOutOfScreen_s, "OffsetRangeMaxOutOfScreen");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mASName_s, "ASName");
}

bool ShootArrow::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104872b4u, 0x104872b8u, 0x1009d9f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1009d9e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009d9d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009d9c8u>>(type);
}

BOTW_EXPORT(0x0227ba08, &ShootArrow::isChangeable);
BOTW_EXPORT(0x023af8bc, &ShootArrow::loadParams_);
BOTW_EXPORT(0x023b0c40, &ShootArrow::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023b0d3c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action

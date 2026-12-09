// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGearRotate.h"

namespace uking::action {

bool GearRotate::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486e9cu, 0x10486ea0u, 0x100612ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100612bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100612acu>>(type);
}

void GearRotate::loadParams_() {
    getStaticParam(&mStopCheckSpdRate_s, "StopCheckSpdRate");
    getStaticParam(&mCheckSpdIdlingRate_s, "CheckSpdIdlingRate");
    getStaticParam(&mIsReverse_s, "IsReverse");
    getStaticParam(&mIsTwoWayGear_s, "IsTwoWayGear");
    getMapUnitParam(&mDgnRotDir_m, "DgnRotDir");
    getMapUnitParam(&mRotateSpeed_m, "RotateSpeed");
}

BOTW_EXPORT(0x0224e730, &GearRotate::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0224e508, &GearRotate::loadParams_);

} // namespace uking::action

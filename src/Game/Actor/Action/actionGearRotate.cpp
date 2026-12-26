// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGearRotate.h"

#include "Game/Actor/Action/actionCommon.h"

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

bool GearRotate::init_(sead::Heap* heap) {
    void* obj_1 = botw::abi::call<void*>(0x0308e5a0u, 8u, heap, 4u);
    if (obj_1 == nullptr) {
        detail::writePtr(this, 0x48, obj_1);
        return true;
    }
    detail::writeField<u32>(obj_1, 0x4, static_cast<u32>(0u));
    detail::writeField<u32>(obj_1, 0x0, static_cast<u32>(0u));
    detail::writePtr(this, 0x48, obj_1);
    return true;
}

void GearRotate::leave_() {
    constexpr u32 kFadeLog = 0x100612dcu;
    if (const auto* sound = detail::ptrOf(mSound))
        sound->fade(kFadeLog);
}

BOTW_EXPORT(0x0224dd90, &GearRotate::init_);
BOTW_EXPORT(0x0224e730, &GearRotate::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0224e508, &GearRotate::loadParams_);
BOTW_EXPORT(0x0224e464, &GearRotate::leave_);

} // namespace uking::action

// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFreeMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void FreeMove::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mSpeedAddRate_s, "SpeedAddRate");
    getStaticParam(&mAngleSpeed_s, "AngleSpeed");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mAllowPitchRotation_s, "AllowPitchRotation");
    getStaticParam(&mASKeyName_s, "ASKeyName");
}

bool FreeMove::init_(sead::Heap* heap) { return true; }

bool FreeMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104882a0u, 0x1048829cu, 0x1005c0ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005c0bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005c0acu>>(type);
}

bool FreeMove::isChangeable() const {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsChangeable_s), 0x0);
    return (val_1) != 0;
}

BOTW_EXPORT(0x0222b5d8, &FreeMove::isChangeable);
BOTW_EXPORT(0x0222aadc, &FreeMove::loadParams_);

BOTW_EXPORT(0x0222a804, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0222a858, &FreeMove::init_);
BOTW_EXPORT(0x0222b51c, &FreeMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

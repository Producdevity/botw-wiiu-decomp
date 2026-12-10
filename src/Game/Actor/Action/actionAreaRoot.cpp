// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAreaRoot.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool AreaRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487670u, 0x10487674u, 0x1001c4a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001c498u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001c488u>>(type);
}

void AreaRoot::loadParams_() {
    getStaticParam(&mAutoSaveInterval_s, "AutoSaveInterval");
    getMapUnitParam(&mCameraPriority_m, "CameraPriority");
    getMapUnitParam(&mAutoSave_m, "AutoSave");
    getMapUnitParam(&mForceCalcInEvent_m, "ForceCalcInEvent");
    getMapUnitParam(&mCameraSet_m, "CameraSet");
    getMapUnitParam(&mShape_m, "Shape");
    getMapUnitParam(&mWarpDestMapName_m, "WarpDestMapName");
    getMapUnitParam(&mWarpDestPosName_m, "WarpDestPosName");
}

bool AreaRoot::init_(sead::Heap* heap) {
    (void)heap;
    botw::abi::call<void>(0x020dfebcu, this);
    detail::writeField<u8>(this, 0x5c, static_cast<u8>(1u));
    botw::abi::call<void>(0x020dff88u, this);
    return true;
}

BOTW_EXPORT(0x020dffa8, &AreaRoot::init_);
BOTW_EXPORT(0x020e0b20, &AreaRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020e0bdc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020e071c, &AreaRoot::loadParams_);

} // namespace uking::action

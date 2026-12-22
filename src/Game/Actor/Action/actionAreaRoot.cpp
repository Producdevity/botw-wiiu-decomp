// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAreaRoot.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

AreaRoot* AreaRoot::construct(AreaRoot* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<AreaRoot*>(detail::allocObject(0x60u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::setVtable(self, 0xc, 0x1001c5a8u);
    detail::writeField<u32>(self, 0x10, 0u);
    detail::writeField<u32>(self, 0x14, 0u);
    detail::writeField<u32>(self, 0x18, 0u);
    detail::writeField<u32>(self, 0x1c, 0u);
    for (s32 off = 0x20; off <= 0x38; off += 8) {
        detail::writeGuestPtr(self, off, 0x10263a00u);
        detail::writeGuestPtr(self, off + 4, 0x10263910u);
    }
    const u32 vx = detail::readGlobal<u32>(0x10549dd0u);
    const u32 vy = detail::readGlobal<u32>(0x10549dd4u);
    const u32 vz = detail::readGlobal<u32>(0x10549dd8u);
    detail::writeField<u32>(self, 0x40, vx);
    detail::writeField<u32>(self, 0x44, vy);
    detail::writeField<u32>(self, 0x48, vz);
    detail::writeField<u32>(self, 0x4c, vx);
    detail::writeField<u32>(self, 0x50, vy);
    detail::writeField<u32>(self, 0x54, vz);
    detail::writeField<u32>(self, 0x58, detail::readGlobal<u32>(0x1001c4e8u));
    detail::writeField<u8>(self, 0x5c, 1u);
    detail::writeField<u8>(self, 0x5d, 0u);
    return self;
}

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

BOTW_EXPORT(0x020dfd40, &AreaRoot::construct);
BOTW_EXPORT(0x020dffa8, &AreaRoot::init_);
BOTW_EXPORT(0x020e0b20, &AreaRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020e0bdc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020e071c, &AreaRoot::loadParams_);

} // namespace uking::action

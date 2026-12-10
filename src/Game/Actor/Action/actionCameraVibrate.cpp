// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCameraVibrate.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void CameraVibrate::loadParams_() {
    getMapUnitParam(&mCameraPattern_m, "CameraPattern");
    getMapUnitParam(&mCameraPower_m, "CameraPower");
    getMapUnitParam(&mCameraRange_m, "CameraRange");
    getStaticParam(&mIsSound_s, "IsSound");
    getStaticParam(&mStartSoundName_s, "StartSoundName");
    getStaticParam(&mLoopSoundName_s, "LoopSoundName");
}

void CameraVibrate::enter_(ksys::act::ai::InlineParamPack* params) {}

bool CameraVibrate::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486decu, 0x10486df0u, 0x1000b47cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000b46cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000b45cu>>(type);
}

bool CameraVibrate::init_(sead::Heap* heap) {
    void* obj_1 = botw::abi::call<void*>(0x0308e5a0u, 8u, heap, 4u);
    if (obj_1 == nullptr) {
        detail::writePtr(this, 0x38, obj_1);
        return true;
    }
    detail::writeField<u32>(obj_1, 0x4, static_cast<u32>(0u));
    detail::writeField<u32>(obj_1, 0x0, static_cast<u32>(0u));
    detail::writePtr(this, 0x38, obj_1);
    return true;
}

void CameraVibrate::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x0339a0d0u, detail::ptrOf(mActor));
    u8 val_2 = detail::readField<u8>(this, 0x30);
    if (static_cast<u32>(val_2) == res_1) {
        return;
    }
    if (res_1 == 0) {
        botw::abi::call<void>(0x0206ceacu, this);
        botw::abi::call<void>(0x0206cec4u, this);
        detail::writeField<u8>(this, 0x30, static_cast<u8>(res_1));
        return;
    } else {
        botw::abi::call<void>(0x0206c930u, this);
        botw::abi::call<void>(0x0206cdc8u, this);
        detail::writeField<u8>(this, 0x30, static_cast<u8>(res_1));
        return;
    }
}

BOTW_EXPORT(0x0206c8dc, &CameraVibrate::init_);
BOTW_EXPORT(0x0206cfb0, &CameraVibrate::calc_);
BOTW_EXPORT(0x0206d0e0, &CameraVibrate::loadParams_);

BOTW_EXPORT(0x0206c92c, &CameraVibrate::enter_);
BOTW_EXPORT(0x0206d368, &CameraVibrate::checkDerivedRuntimeTypeInfo);

} // namespace uking::action

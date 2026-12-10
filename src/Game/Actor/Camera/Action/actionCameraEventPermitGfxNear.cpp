// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventPermitGfxNear.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool CameraEventPermitGfxNear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc4cu, 0x104905b0u, 0x101b7ac0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b7ab0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b7aa0u>>(type);
}

bool CameraEventPermitGfxNear::oneShot_() {
    if (detail::ptrOf(mActor) == nullptr) {
        return true;
    }
    auto* gval_1 = detail::readGlobalPtr(0x10486c40u);
    if (gval_1 != nullptr) {
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x1048e520u));
        if (res_2 == 0) {
            return true;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return true;
        }
        botw::abi::call<void>(0x02c0f260u, detail::fieldPtr(detail::ptrOf(mActor), 0xcb8), 0x1000u);
        return true;
    } else {
        detail::writeGlobal<u32>(0x10486c40u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x1048e520u, static_cast<u32>(0x101b7ae0u));
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x1048e520u));
        if (res_3 == 0) {
            return true;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return true;
        }
        botw::abi::call<void>(0x02c0f260u, detail::fieldPtr(detail::ptrOf(mActor), 0xcb8), 0x1000u);
        return true;
    }
}

BOTW_EXPORT(0x02bc0f30, &CameraEventPermitGfxNear::oneShot_);
BOTW_EXPORT(0x02bc0ecc, &constructAction<CameraEventPermitGfxNear, 0x101b7af8u>);
BOTW_EXPORT(0x02bc10b0, &CameraEventPermitGfxNear::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02bc116c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action

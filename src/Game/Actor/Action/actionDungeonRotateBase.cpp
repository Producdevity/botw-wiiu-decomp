// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDungeonRotateBase.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct XLinkEventView {
    BOTW_PAD(0x00, 0x0c);
    be<u32> mCreateId;
    gptr<void> mUser;
    gptr<be<u32>> mResPtr;
};
BOTW_CHECK_OFFSET(XLinkEventView, mCreateId, 0x0c);
BOTW_CHECK_OFFSET(XLinkEventView, mUser, 0x10);
BOTW_CHECK_OFFSET(XLinkEventView, mResPtr, 0x14);

struct XLinkHandleView {
    gptr<XLinkEventView> mEvent;
    be<u32> mCreateId;
};
BOTW_CHECK_OFFSET(XLinkHandleView, mEvent, 0x00);
BOTW_CHECK_OFFSET(XLinkHandleView, mCreateId, 0x04);

void fadeAndKillHandle(XLinkHandleView* handle) {
    if (!handle) {
        return;
    }
    auto* ev = detail::ptrOf(handle->mEvent);
    if (!ev || static_cast<u32>(ev->mCreateId) != static_cast<u32>(handle->mCreateId)) {
        return;
    }
    auto* user = detail::ptrOf(ev->mUser);
    const u32 res = static_cast<u32>(*detail::ptrOf(ev->mResPtr));
    botw::abi::call<void>(0x03b9f470u, user, detail::globalPtr(0x10036188u), res);
    auto* evAgain = detail::ptrOf(handle->mEvent);
    botw::abi::call<void>(0x03ba12a8u, user, evAgain, detail::globalPtr(0x10036188u),
                          static_cast<u32>(*detail::ptrOf(evAgain->mResPtr)));
    botw::abi::call<void>(0x03b95ad8u, detail::ptrOf(handle->mEvent), -1);
}

} // namespace

void DungeonRotateBase::destroy(DungeonRotateBase* self, u32 flags) {
    if (!self)
        return;

#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x10036318u);
#endif
    if (void* handle = detail::ptrOf(self->mSoundHandleA); handle != nullptr) {
        botw::abi::call<void>(ksys::act::ai::ActionBase::kOperatorDelete, handle);
        self->mSoundHandleA = nullptr;
    }
    if (void* handle = detail::ptrOf(self->mSoundHandleB); handle != nullptr) {
        botw::abi::call<void>(ksys::act::ai::ActionBase::kOperatorDelete, handle);
        self->mSoundHandleB = nullptr;
    }
    botw::abi::call<void>(ksys::act::ai::ActionBase::kParamPackDtor, &self->mParams, 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(ksys::act::ai::ActionBase::kOperatorDelete, self);
}

void DungeonRotateBase::leave_() {
    fadeAndKillHandle(reinterpret_cast<XLinkHandleView*>(detail::ptrOf(mSoundHandleA)));
    fadeAndKillHandle(reinterpret_cast<XLinkHandleView*>(detail::ptrOf(mSoundHandleB)));
}

void DungeonRotateBase::loadParams_() {
    getStaticParam(&mRotateAxisIndex_s, "RotateAxisIndex");
    getMapUnitParam(&mInitDgnPriority_m, "InitDgnPriority");
    getMapUnitParam(&mCameraPattern_m, "CameraPattern");
    getMapUnitParam(&mRemainsPartType_m, "RemainsPartType");
    getMapUnitParam(&mTiltAngularSpeed_m, "TiltAngularSpeed");
    getMapUnitParam(&mInitDgnRotRad_m, "InitDgnRotRad");
    getMapUnitParam(&mCameraPower_m, "CameraPower");
    getMapUnitParam(&mCameraRange_m, "CameraRange");
    getMapUnitParam(&mVelocityControlRate_m, "VelocityControlRate");
    getMapUnitParam(&mAngleVelocityControlAccelDeg_m, "AngleVelocityControlAccelDeg");
}

bool DungeonRotateBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487eb8u, 0x10487ebcu, 0x10036178u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10036168u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10036158u>>(type);
}

BOTW_EXPORT(0x02175efc, &DungeonRotateBase::destroy);
BOTW_EXPORT(0x02176c28, &DungeonRotateBase::leave_);
BOTW_EXPORT(0x02176d44, &DungeonRotateBase::loadParams_);

BOTW_EXPORT(0x021778b8, &DungeonRotateBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
